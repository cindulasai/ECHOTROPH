#pragma once

#include "core/Finite.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace echotroph {

[[nodiscard]] inline std::pair<float, float> equalPower(float position) noexcept {
    const auto t = std::clamp(sanitizeFinite(position), 0.0F, 1.0F);
    const auto angle = t * std::numbers::pi_v<float> * 0.5F;
    return {std::cos(angle), std::sin(angle)};
}

[[nodiscard]] inline float sqrtHann(float phase) noexcept {
    const auto p = std::clamp(sanitizeFinite(phase), 0.0F, 1.0F);
    return std::sin(std::numbers::pi_v<float> * p);
}

} // namespace echotroph
