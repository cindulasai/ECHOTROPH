#pragma once

#include <array>
#include <atomic>
#include <cstddef>

namespace echotroph {

template <typename T, std::size_t Capacity> class SpscQueue final {
    static_assert(Capacity >= 2);

  public:
    [[nodiscard]] bool tryPush(const T& value) noexcept(noexcept(data_[0] = value)) {
        const auto write = write_.load(std::memory_order_relaxed);
        const auto next = increment(write);
        if (next == read_.load(std::memory_order_acquire)) return false;
        data_[write] = value;
        write_.store(next, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool tryPop(T& value) noexcept(noexcept(value = data_[0])) {
        const auto read = read_.load(std::memory_order_relaxed);
        if (read == write_.load(std::memory_order_acquire)) return false;
        value = data_[read];
        read_.store(increment(read), std::memory_order_release);
        return true;
    }

  private:
    [[nodiscard]] static constexpr std::size_t increment(std::size_t index) noexcept {
        return (index + 1) % Capacity;
    }

    std::array<T, Capacity> data_{};
    alignas(64) std::atomic<std::size_t> write_{0};
    alignas(64) std::atomic<std::size_t> read_{0};
};

} // namespace echotroph
