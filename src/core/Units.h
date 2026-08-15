#pragma once

#include "core/Finite.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace echotroph {

struct Samples final {
    std::int64_t value{};
};
struct Seconds final {
    double value{};
};
struct Hertz final {
    double value{};
};
struct Decibels final {
    double value{};
};
struct Cents final {
    double value{};
};
struct Ratio final {
    double value{1.0};
};
struct Gain final {
    double value{1.0};
};

struct Normalized final {
    float value{};

    [[nodiscard]] static constexpr Normalized clamped(float input) noexcept {
        input = sanitizeFinite(input);
        return {std::clamp(input, 0.0F, 1.0F)};
    }
};

[[nodiscard]] inline Samples toSamples(Seconds seconds, double sampleRate) noexcept {
    const auto safeSeconds = std::max(0.0, sanitizeFinite(seconds.value));
    const auto safeRate = std::max(1.0, sanitizeFinite(sampleRate, 1.0));
    return {static_cast<std::int64_t>(std::llround(safeSeconds * safeRate))};
}

[[nodiscard]] inline Seconds toSeconds(Samples samples, double sampleRate) noexcept {
    const auto safeRate = std::max(1.0, sanitizeFinite(sampleRate, 1.0));
    return {static_cast<double>(samples.value) / safeRate};
}

[[nodiscard]] inline Ratio centsToRatio(Cents cents) noexcept {
    return {std::exp2(sanitizeFinite(cents.value) / 1200.0)};
}

[[nodiscard]] inline Gain decibelsToGain(Decibels decibels) noexcept {
    return {std::pow(10.0, sanitizeFinite(decibels.value) / 20.0)};
}

} // namespace echotroph
