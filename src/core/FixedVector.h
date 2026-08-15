#pragma once

#include <array>
#include <cstddef>

namespace echotroph {

template <typename T, std::size_t Capacity> class FixedVector final {
  public:
    [[nodiscard]] constexpr bool tryPush(const T& value) noexcept(noexcept(data_[size_] = value)) {
        if (size_ >= Capacity) return false;
        data_[size_++] = value;
        return true;
    }

    constexpr void clear() noexcept { size_ = 0; }
    [[nodiscard]] constexpr std::size_t size() const noexcept { return size_; }
    [[nodiscard]] constexpr std::size_t capacity() const noexcept { return Capacity; }
    [[nodiscard]] constexpr bool empty() const noexcept { return size_ == 0; }
    [[nodiscard]] constexpr bool full() const noexcept { return size_ == Capacity; }

    [[nodiscard]] constexpr T& operator[](std::size_t index) noexcept { return data_[index]; }
    [[nodiscard]] constexpr const T& operator[](std::size_t index) const noexcept {
        return data_[index];
    }
    [[nodiscard]] constexpr T* begin() noexcept { return data_.data(); }
    [[nodiscard]] constexpr T* end() noexcept { return data_.data() + size_; }
    [[nodiscard]] constexpr const T* begin() const noexcept { return data_.data(); }
    [[nodiscard]] constexpr const T* end() const noexcept { return data_.data() + size_; }

  private:
    std::array<T, Capacity> data_{};
    std::size_t size_{};
};

} // namespace echotroph
