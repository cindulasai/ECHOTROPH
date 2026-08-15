#include "organisms/Tide.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

bool Tide::prepare(double sampleRate, std::size_t maximumDelay) {
    sampleRate_ = sampleRate;
    for (std::size_t i = 0; i < left_.size(); ++i) {
        if (!left_[i].prepare(maximumDelay) || !right_[i].prepare(maximumDelay)) return false;
        damping_[i].prepare(sampleRate, 1'500.0 + static_cast<double>(i) * 210.0);
    }
    reset();
    return true;
}

void Tide::reset() noexcept {
    for (auto& line : left_)
        line.reset();
    for (auto& line : right_)
        line.reset();
    for (auto& filter : damping_)
        filter.reset();
    feedback_.fill(0.0F);
}

AudioFrame Tide::process(AudioFrame live, const OrganismContext& c) noexcept {
    static constexpr std::array ratios{1.0F,   1.125F, 1.25F, 1.3333F, 1.5F,    1.6667F,
                                       1.875F, 2.0F,   2.25F, 2.5F,    2.6667F, 3.0F};
    AudioFrame output{live.left * 0.04F, live.right * 0.04F};
    const auto base =
        static_cast<float>(sampleRate_ * (0.012 + c.parameters.time * c.parameters.time * 0.18));
    const auto feedbackGain = 0.15F + c.parameters.regen * 0.72F;
    const auto memoryDelay =
        1.0F + c.parameters.memory * c.parameters.memory *
                   static_cast<float>(std::max<std::size_t>(2, c.memory.tape().size()) - 2);
    const auto remembered = c.memory.readDelay(memoryDelay);
    const auto memoryBlend = 0.08F + c.parameters.memory * 0.52F;
    const AudioFrame source{live.left * (1.0F - memoryBlend) + remembered.left * memoryBlend,
                            live.right * (1.0F - memoryBlend) + remembered.right * memoryBlend};
    for (std::size_t i = 0; i < left_.size(); ++i) {
        const auto voice =
            std::clamp(c.parameters.activity * 12.0F + 1.0F - static_cast<float>(i), 0.0F, 1.0F);
        const auto drift = std::sin(static_cast<double>(c.sample) *
                                    (0.00007 + 0.000009 * static_cast<double>(i))) *
                           c.parameters.temper * static_cast<float>(sampleRate_ * 0.004);
        const auto ratio = 1.0F + (ratios[i] - 1.0F) * c.parameters.form;
        const auto delay = std::max(1.0F, base * ratio + static_cast<float>(drift));
        const auto tapL = left_[i].read(delay);
        const auto tapR = right_[i].read(delay * (1.001F + 0.0007F * static_cast<float>(i)));
        const auto damped = damping_[i].process(0.5F * (tapL + tapR));
        feedback_[i] = damped;
        left_[i].push(source.left * (0.06F + voice * 0.16F) + feedback_[i] * feedbackGain);
        right_[i].push(source.right * (0.06F + voice * 0.16F) +
                       feedback_[(i + 5) % feedback_.size()] * feedbackGain);
        const auto pan = (static_cast<float>(i) / 11.0F) * c.parameters.form;
        output.left += tapL * (1.0F - 0.65F * pan) * (0.025F + voice * 0.1F);
        output.right += tapR * (0.35F + 0.65F * pan) * (0.025F + voice * 0.1F);
    }
    return output;
}

std::size_t Tide::allocatedDelayBytes() const noexcept {
    std::size_t samples = 0;
    for (const auto& line : left_)
        samples += line.capacity();
    for (const auto& line : right_)
        samples += line.capacity();
    return samples * sizeof(float);
}

} // namespace echotroph
