#pragma once

#include "organisms/OrganismCommon.h"

#include <array>

namespace echotroph {

class Weave final {
  public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const OrganismContext& context) noexcept;

  private:
    std::array<float, 8> delays_{};
    double sampleRate_{48'000.0};
    std::int64_t nextRetarget_{};
};

} // namespace echotroph
