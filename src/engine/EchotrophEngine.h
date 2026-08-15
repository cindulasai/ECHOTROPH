#pragma once

#include "core/Smoother.h"
#include "engine/InputConditioner.h"
#include "engine/ParameterTimeline.h"
#include "engine/StereoSafety.h"
#include "memory/LivingMemory.h"
#include "organisms/OrganismRack.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace echotroph {

struct PrepareSpec final {
    double sampleRate{48'000.0};
    std::uint32_t maximumBlockSize{512};
    std::uint32_t inputChannels{2};
    std::uint32_t outputChannels{2};
    double memorySeconds{32.0};
};

class EchotrophEngine final {
  public:
    [[nodiscard]] bool prepare(const PrepareSpec& spec);
    void reset() noexcept;
    void setParameter(ParameterId id, float normalized) noexcept;
    [[nodiscard]] bool addParameterEvent(ParameterEvent event) noexcept;
    void process(const float* inputLeft, const float* inputRight, float* outputLeft,
                 float* outputRight, std::size_t samples) noexcept;
    [[nodiscard]] const Parameters& parameters() const noexcept { return parameters_; }
    [[nodiscard]] float safetyGainReductionDb() const noexcept { return safety_.gainReductionDb(); }
    [[nodiscard]] std::uint64_t invalidInputSamples() const noexcept {
        return input_.invalidSamples();
    }
    [[nodiscard]] std::size_t memoryNodeCount() const noexcept { return memory_.nodeCount(); }
    [[nodiscard]] std::size_t allocatedAudioBytes() const noexcept {
        return memory_.allocatedAudioBytes() + organisms_.allocatedDelayBytes();
    }

  private:
    static constexpr std::size_t continuousParameterCount = 10;
    void advanceSmoothedParameters() noexcept;

    InputConditioner input_;
    StereoSafety safety_;
    LivingMemory memory_;
    OrganismRack organisms_;
    ParameterTimeline timeline_;
    Parameters parameters_{};
    Parameters renderParameters_{};
    std::array<LinearSmoother, continuousParameterCount> smoothers_{};
    double sampleRate_{48'000.0};
    std::uint32_t maximumBlockSize_{512};
    std::uint32_t smoothingSamples_{1};
    std::int64_t absoluteSample_{};
    std::uint64_t seed_{0x4543484f54524f50ULL};
    bool previousHold_{};
};

} // namespace echotroph
