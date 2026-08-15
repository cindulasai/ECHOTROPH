#pragma once

#include "core/Finite.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace echotroph {

class DcBlocker final {
  public:
    void prepare(double sampleRate, double cutoffHz) noexcept {
        const auto rate = std::max(1.0, sanitizeFinite(sampleRate, 48'000.0));
        const auto cutoff = std::clamp(sanitizeFinite(cutoffHz, 10.0), 0.1, rate * 0.25);
        coefficient_ = static_cast<float>(std::exp(-2.0 * std::numbers::pi * cutoff / rate));
        reset();
    }

    void reset() noexcept { previousInput_ = previousOutput_ = 0.0F; }

    [[nodiscard]] float process(float input) noexcept {
        input = sanitizeFinite(input);
        const auto output = input - previousInput_ + coefficient_ * previousOutput_;
        previousInput_ = input;
        previousOutput_ = flushDenormal(output);
        return previousOutput_;
    }

  private:
    float coefficient_{0.995F};
    float previousInput_{};
    float previousOutput_{};
};

class OnePoleLowpass final {
  public:
    void prepare(double sampleRate, double cutoffHz) noexcept {
        const auto rate = std::max(1.0, sanitizeFinite(sampleRate, 48'000.0));
        const auto cutoff = std::clamp(sanitizeFinite(cutoffHz, 1'000.0), 0.1, rate * 0.49);
        coefficient_ = static_cast<float>(1.0 - std::exp(-2.0 * std::numbers::pi * cutoff / rate));
    }

    void reset(float value = 0.0F) noexcept { state_ = sanitizeFinite(value); }

    [[nodiscard]] float process(float input) noexcept {
        state_ += coefficient_ * (sanitizeFinite(input) - state_);
        state_ = flushDenormal(state_);
        return state_;
    }

  private:
    float coefficient_{1.0F};
    float state_{};
};

} // namespace echotroph
