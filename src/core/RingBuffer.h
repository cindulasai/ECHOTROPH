#pragma once

#include <array>
#include <cstddef>

namespace echotroph {

template <typename T, std::size_t Capacity> class RingBuffer final {
    static_assert(Capacity > 0);

  public:
    constexpr void push(const T& value) noexcept(noexcept(data_[write_] = value)) {
        data_[write_] = value;
        write_ = (write_ + 1) % Capacity;
        if (size_ < Capacity) ++size_;
    }

    [[nodiscard]] constexpr T readDelay(std::size_t delay) const noexcept {
        if (size_ == 0 || delay >= size_) return {};
        const auto newest = (write_ + Capacity - 1) % Capacity;
        return data_[(newest + Capacity - (delay % Capacity)) % Capacity];
    }

    constexpr void clear() noexcept {
        data_.fill(T{});
        write_ = 0;
        size_ = 0;
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept { return size_; }
    [[nodiscard]] constexpr bool full() const noexcept { return size_ == Capacity; }

  private:
    std::array<T, Capacity> data_{};
    std::size_t write_{};
    std::size_t size_{};
};

} // namespace echotroph
