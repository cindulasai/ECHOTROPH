#pragma once

#include "core/Filters.h"
#include "core/FractionalDelay.h"
#include "organisms/OrganismCommon.h"

#include <array>

namespace echotroph {

class Tide final {
  public:
    [[nodiscard]] bool prepare(double sampleRate, std::size_t maximumDelay);
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const OrganismContext& context) noexcept;
    [[nodiscard]] std::size_t allocatedDelayBytes() const noexcept;

  private:
    std::array<FractionalDelay, 12> left_;
    std::array<FractionalDelay, 12> right_;
    std::array<OnePoleLowpass, 12> damping_;
    std::array<float, 12> feedback_{};
    double sampleRate_{48'000.0};
};

} // namespace echotroph
