#pragma once

#include "core/Filters.h"
#include "core/FractionalDelay.h"
#include "organisms/OrganismCommon.h"

#include <array>

namespace echotroph {

class Bloom final {
  public:
    [[nodiscard]] bool prepare(double sampleRate, std::size_t maximumDelay);
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const OrganismContext& context) noexcept;
    [[nodiscard]] std::size_t allocatedDelayBytes() const noexcept;

  private:
    std::array<FractionalDelay, 16> lines_;
    std::array<OnePoleLowpass, 16> damping_;
    std::array<float, 16> state_{};
    std::array<float, 16> mixed_{};
    std::array<float, 16> delays_{};
    double sampleRate_{48'000.0};
};

} // namespace echotroph
