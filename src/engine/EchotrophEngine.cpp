#include "engine/EchotrophEngine.h"

#include "core/Finite.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace echotroph {
namespace {

[[nodiscard]] constexpr bool isContinuous(ParameterId id) noexcept {
    return id >= ParameterId::memory && id <= ParameterId::outputTrim;
}

[[nodiscard]] constexpr std::size_t smootherIndex(ParameterId id) noexcept {
    return static_cast<std::size_t>(id) - static_cast<std::size_t>(ParameterId::memory);
}

} // namespace

bool EchotrophEngine::prepare(const PrepareSpec& spec) {
    if (!std::isfinite(spec.sampleRate) || spec.sampleRate < 1'000.0 ||
        spec.sampleRate > 384'000.0 || spec.maximumBlockSize == 0 || spec.outputChannels == 0 ||
        spec.outputChannels > 2 || spec.inputChannels == 0 || spec.inputChannels > 2 ||
        !std::isfinite(spec.memorySeconds) || spec.memorySeconds <= 0.0 ||
        spec.memorySeconds > 32.0)
        return false;
    sampleRate_ = spec.sampleRate;
    maximumBlockSize_ = spec.maximumBlockSize;
    const auto memorySamplesDouble = std::ceil(spec.sampleRate * spec.memorySeconds);
    if (memorySamplesDouble > static_cast<double>(std::numeric_limits<std::size_t>::max()))
        return false;
    const auto memorySamples = static_cast<std::size_t>(memorySamplesDouble);
    if (!memory_.prepare(sampleRate_, memorySamples) ||
        !organisms_.prepare(sampleRate_, memorySamples))
        return false;
    input_.prepare(sampleRate_);
    safety_.prepare(sampleRate_);
    parameters_ = defaultParameters();
    renderParameters_ = parameters_;
    smoothingSamples_ =
        std::max<std::uint32_t>(1, static_cast<std::uint32_t>(std::lround(sampleRate_ * 0.02)));
    for (auto id = ParameterId::memory; id <= ParameterId::outputTrim;
         id = static_cast<ParameterId>(static_cast<std::uint8_t>(id) + 1))
        smoothers_[smootherIndex(id)].reset(parameterValue(parameters_, id));
    timeline_.clear();
    absoluteSample_ = 0;
    previousHold_ = false;
    return true;
}

void EchotrophEngine::reset() noexcept {
    input_.reset();
    safety_.reset();
    memory_.reset();
    organisms_.reset();
    timeline_.clear();
    renderParameters_ = parameters_;
    for (auto id = ParameterId::memory; id <= ParameterId::outputTrim;
         id = static_cast<ParameterId>(static_cast<std::uint8_t>(id) + 1))
        smoothers_[smootherIndex(id)].reset(parameterValue(parameters_, id));
    absoluteSample_ = 0;
    previousHold_ = false;
}

void EchotrophEngine::setParameter(ParameterId id, float normalized) noexcept {
    const auto previous = parameterValue(parameters_, id);
    applyParameter(parameters_, id, normalized);
    const auto target = parameterValue(parameters_, id);
    if (isContinuous(id) && target != previous)
        smoothers_[smootherIndex(id)].setTarget(target, smoothingSamples_);
}

bool EchotrophEngine::addParameterEvent(ParameterEvent event) noexcept {
    return timeline_.add(event);
}

void EchotrophEngine::advanceSmoothedParameters() noexcept {
    renderParameters_ = parameters_;
    renderParameters_.memory = smoothers_[smootherIndex(ParameterId::memory)].next();
    renderParameters_.temper = smoothers_[smootherIndex(ParameterId::temper)].next();
    renderParameters_.activity = smoothers_[smootherIndex(ParameterId::activity)].next();
    renderParameters_.form = smoothers_[smootherIndex(ParameterId::form)].next();
    renderParameters_.time = smoothers_[smootherIndex(ParameterId::time)].next();
    renderParameters_.regen = smoothers_[smootherIndex(ParameterId::regen)].next();
    renderParameters_.space = smoothers_[smootherIndex(ParameterId::space)].next();
    renderParameters_.mix = smoothers_[smootherIndex(ParameterId::mix)].next();
    renderParameters_.inputTrim = smoothers_[smootherIndex(ParameterId::inputTrim)].next();
    renderParameters_.outputTrim = smoothers_[smootherIndex(ParameterId::outputTrim)].next();
}

void EchotrophEngine::process(const float* inputLeft, const float* inputRight, float* outputLeft,
                              float* outputRight, std::size_t samples) noexcept {
    if (outputLeft == nullptr || outputRight == nullptr) return;
    timeline_.prepareBlock(
        static_cast<std::uint32_t>(std::min<std::size_t>(samples, maximumBlockSize_)));
    for (std::size_t index = 0; index < samples; ++index) {
        ParameterEvent event{};
        while (timeline_.popAt(static_cast<std::uint32_t>(index), event))
            setParameter(event.id, event.normalized);

        advanceSmoothedParameters();
        input_.setTrimNormalized(renderParameters_.inputTrim);
        const auto left = inputLeft != nullptr ? inputLeft[index] : 0.0F;
        const auto right = inputRight != nullptr ? inputRight[index] : left;
        const auto dry = input_.process({left, right});
        if (renderParameters_.hold != previousHold_) {
            memory_.setHold(renderParameters_.hold,
                            {renderParameters_.memory, renderParameters_.temper, seed_},
                            absoluteSample_);
            previousHold_ = renderParameters_.hold;
        }
        memory_.push(dry, absoluteSample_);
        const auto wet =
            organisms_.process(dry, memory_, renderParameters_, absoluteSample_, seed_);
        const auto output =
            safety_.process(dry, wet, renderParameters_.space, renderParameters_.mix,
                            renderParameters_.outputTrim, renderParameters_.bypass);
        outputLeft[index] = output.left;
        outputRight[index] = output.right;
        ++absoluteSample_;
    }
    timeline_.clear();
}

} // namespace echotroph
