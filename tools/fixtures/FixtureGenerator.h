#pragma once

#include "core/AudioFrame.h"

#include <cstdint>

namespace echotroph {

enum class FixtureKind { sustainedLyraLike, impulse, noise, sweep };

class FixtureGenerator final {
  public:
    FixtureGenerator(double sampleRate, std::uint64_t seed) noexcept;
    [[nodiscard]] AudioFrame sample(FixtureKind kind, std::int64_t index) const noexcept;

  private:
    double sampleRate_;
    std::uint64_t seed_;
};

} // namespace echotroph
