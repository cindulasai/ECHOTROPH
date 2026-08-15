#pragma once

#include "core/KeyedRandom.h"

#include <algorithm>
#include <cstdint>

namespace echotroph {

class LatticeNoise final {
  public:
    constexpr LatticeNoise(RandomKey baseKey, std::int64_t intervalSamples) noexcept
        : baseKey_(baseKey), interval_(std::max<std::int64_t>(1, intervalSamples)) {}

    [[nodiscard]] float valueAt(std::int64_t sample) const noexcept {
        const auto point = floorDivide(sample, interval_);
        const auto local = sample - point * interval_;
        const auto phase = static_cast<float>(local) / static_cast<float>(interval_);
        const auto smooth = phase * phase * phase * (phase * (phase * 6.0F - 15.0F) + 10.0F);
        auto leftKey = baseKey_;
        auto rightKey = baseKey_;
        leftKey.event ^= static_cast<std::uint64_t>(point);
        rightKey.event ^= static_cast<std::uint64_t>(point + 1);
        const auto left = keyedBipolar(leftKey);
        const auto right = keyedBipolar(rightKey);
        return std::clamp(left + smooth * (right - left), -1.0F, 1.0F);
    }

  private:
    [[nodiscard]] static constexpr std::int64_t floorDivide(std::int64_t value,
                                                            std::int64_t divisor) noexcept {
        const auto quotient = value / divisor;
        const auto remainder = value % divisor;
        return remainder < 0 ? quotient - 1 : quotient;
    }

    RandomKey baseKey_;
    std::int64_t interval_;
};

} // namespace echotroph
