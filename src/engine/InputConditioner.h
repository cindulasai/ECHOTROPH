#pragma once

#include "core/AudioFrame.h"
#include "core/Filters.h"

#include <cstdint>

namespace echotroph {

class InputConditioner final {
  public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    void setTrimNormalized(float normalized) noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame input) noexcept;
    [[nodiscard]] std::uint64_t invalidSamples() const noexcept { return invalidSamples_; }

  private:
    DcBlocker leftDc_;
    DcBlocker rightDc_;
    float gain_{1.0F};
    std::uint64_t invalidSamples_{};
};

} // namespace echotroph
