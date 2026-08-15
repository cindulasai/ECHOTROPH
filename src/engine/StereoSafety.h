#pragma once

#include "core/AudioFrame.h"

namespace echotroph {

class StereoSafety final {
  public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame dry, AudioFrame wet, float space, float mix,
                                     float outputTrim, bool bypass) noexcept;
    [[nodiscard]] float gainReductionDb() const noexcept { return gainReductionDb_; }

  private:
    float releaseCoefficient_{0.999F};
    float safetyGain_{1.0F};
    float bypassMix_{0.0F};
    float gainReductionDb_{};
    bool firstSample_{true};
};

} // namespace echotroph
