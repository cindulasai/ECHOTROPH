#pragma once

#include "core/Finite.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace echotroph {

class FractionalDelay final {
  public:
    [[nodiscard]] bool prepare(std::size_t capacity) {
        if (capacity < 4) return false;
        buffer_.assign(capacity, 0.0F);
        write_ = 0;
        size_ = 0;
        return true;
    }

    void reset() noexcept {
        std::fill(buffer_.begin(), buffer_.end(), 0.0F);
        write_ = 0;
        size_ = 0;
    }

    void push(float sample) noexcept {
        if (buffer_.empty()) return;
        buffer_[write_] = sanitizeFinite(sample);
        write_ = (write_ + 1) % buffer_.size();
        size_ = std::min(size_ + 1, buffer_.size());
    }

    [[nodiscard]] float read(float delaySamples) const noexcept {
        if (size_ == 0) return 0.0F;
        const auto maximum = static_cast<float>(size_ - 1);
        const auto delay = std::clamp(sanitizeFinite(delaySamples), 0.0F, maximum);
        const auto lower = static_cast<std::size_t>(std::floor(delay));
        const auto fraction = delay - static_cast<float>(lower);
        const auto a = readInteger(lower);
        const auto b = readInteger(std::min(lower + 1, size_ - 1));
        return a + fraction * (b - a);
    }

    [[nodiscard]] std::size_t capacity() const noexcept { return buffer_.size(); }

  private:
    [[nodiscard]] float readInteger(std::size_t delay) const noexcept {
        const auto newest = (write_ + buffer_.size() - 1) % buffer_.size();
        return buffer_[(newest + buffer_.size() - (delay % buffer_.size())) % buffer_.size()];
    }

    std::vector<float> buffer_;
    std::size_t write_{};
    std::size_t size_{};
};

} // namespace echotroph
