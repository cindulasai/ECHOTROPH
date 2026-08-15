#pragma once

#include "core/Finite.h"

#include <algorithm>
#include <cstdint>

namespace echotroph {

class LinearSmoother final {
  public:
    void reset(float value) noexcept {
        current_ = target_ = sanitizeFinite(value);
        increment_ = 0.0F;
        remaining_ = 0;
    }

    void setTarget(float value, std::uint32_t samples) noexcept {
        target_ = sanitizeFinite(value, current_);
        remaining_ = samples;
        if (samples == 0) {
            current_ = target_;
            increment_ = 0.0F;
        } else {
            increment_ = (target_ - current_) / static_cast<float>(samples);
        }
    }

    [[nodiscard]] float next() noexcept {
        if (remaining_ == 0) return current_;
        current_ += increment_;
        if (--remaining_ == 0) current_ = target_;
        return current_;
    }

    [[nodiscard]] float current() const noexcept { return current_; }

  private:
    float current_{};
    float target_{};
    float increment_{};
    std::uint32_t remaining_{};
};

} // namespace echotroph
