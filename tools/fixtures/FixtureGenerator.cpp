#include "fixtures/FixtureGenerator.h"

#include "core/KeyedRandom.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace echotroph {

FixtureGenerator::FixtureGenerator(double sampleRate, std::uint64_t seed) noexcept
    : sampleRate_(std::max(1.0, sampleRate)), seed_(seed) {
}

AudioFrame FixtureGenerator::sample(FixtureKind kind, std::int64_t index) const noexcept {
    const auto time = static_cast<double>(index) / sampleRate_;
    switch (kind) {
    case FixtureKind::impulse: {
        const auto value = index == 0 ? 0.8F : 0.0F;
        return {value, value};
    }
    case FixtureKind::noise: {
        const auto value =
            keyedBipolar({seed_, 0, static_cast<std::uint64_t>(index), 0, 0}) * 0.25F;
        return {value, value};
    }
    case FixtureKind::sweep: {
        const auto phase = 2.0 * std::numbers::pi * (40.0 * time + 160.0 * time * time);
        const auto value = static_cast<float>(std::sin(phase) * 0.35);
        return {value, value};
    }
    case FixtureKind::sustainedLyraLike: {
        const auto wander = 1.0 + 0.018 * std::sin(2.0 * std::numbers::pi * 0.071 * time) +
                            0.009 * std::sin(2.0 * std::numbers::pi * 0.113 * time);
        const auto body = 0.24 * std::sin(2.0 * std::numbers::pi * 73.0 * wander * time) +
                          0.17 * std::sin(2.0 * std::numbers::pi * 111.7 * time +
                                          0.8 * std::sin(2.0 * std::numbers::pi * 0.19 * time)) +
                          0.09 * std::sin(2.0 * std::numbers::pi * 183.3 * time);
        const auto noise = static_cast<double>(keyedBipolar(
                               {seed_, 0, static_cast<std::uint64_t>(index / 8), 0, 2})) *
                           0.025;
        const auto gesture = 0.72 + 0.18 * std::sin(2.0 * std::numbers::pi * 0.037 * time);
        const auto value = static_cast<float>(std::clamp((body + noise) * gesture, -0.85, 0.85));
        return {value, value};
    }
    }
    return {};
}

} // namespace echotroph
