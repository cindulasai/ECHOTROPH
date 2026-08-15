#pragma once

#include "organisms/OrganismCommon.h"

#include <array>

namespace echotroph {

class Murmur final {
  public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const OrganismContext& context) noexcept;

  private:
    struct Grain {
        bool active{};
        std::int64_t start{};
        std::int64_t anchor{};
        int duration{};
        float ratio{1.0F};
        float pan{};
    };
    std::array<Grain, 48> grains_{};
    double sampleRate_{48'000.0};
    std::int64_t nextSpawn_{};
    std::uint64_t grainId_{};
};

} // namespace echotroph
