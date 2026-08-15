#pragma once

#include "engine/Parameters.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace echotroph {

struct ParameterEvent final {
    std::uint32_t offset{};
    ParameterId id{};
    float normalized{};
};

class ParameterTimeline final {
  public:
    static constexpr std::size_t capacity = 256;

    [[nodiscard]] bool add(ParameterEvent event) noexcept;
    void prepareBlock(std::uint32_t blockSamples) noexcept;
    [[nodiscard]] bool popAt(std::uint32_t offset, ParameterEvent& event) noexcept;
    void clear() noexcept;
    [[nodiscard]] bool overflowed() const noexcept { return overflowed_; }

  private:
    std::array<ParameterEvent, capacity> events_{};
    std::size_t size_{};
    std::size_t read_{};
    bool overflowed_{};
};

} // namespace echotroph
