#pragma once

#include "core/AudioFrame.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace echotroph {

class LivingTape final {
  public:
    [[nodiscard]] bool prepare(std::size_t capacity);
    void reset() noexcept;
    void push(AudioFrame frame) noexcept;
    [[nodiscard]] AudioFrame readDelay(float delaySamples) const noexcept;
    [[nodiscard]] std::optional<AudioFrame> readAbsolute(std::int64_t index) const noexcept;
    [[nodiscard]] std::int64_t newestIndex() const noexcept { return newest_; }
    [[nodiscard]] std::int64_t oldestIndex() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] std::size_t capacity() const noexcept { return left_.size(); }

  private:
    [[nodiscard]] AudioFrame readIntegerDelay(std::size_t delay) const noexcept;

    std::vector<float> left_;
    std::vector<float> right_;
    std::size_t write_{};
    std::size_t size_{};
    std::int64_t newest_{-1};
};

} // namespace echotroph
