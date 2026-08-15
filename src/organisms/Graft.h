#pragma once

#include "organisms/OrganismCommon.h"

namespace echotroph {

class Graft final {
  public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const OrganismContext& context) noexcept;

  private:
    double sampleRate_{48'000.0};
    std::int64_t anchor_{};
    std::int64_t segmentStart_{};
    std::int64_t segmentLength_{1};
};

} // namespace echotroph
