#pragma once

#include <cmath>
#include <concepts>
#include <limits>
#include <type_traits>

namespace echotroph {

template <std::floating_point T>
[[nodiscard]] constexpr T sanitizeFinite(T value, T fallback = T{}) noexcept {
    return std::isfinite(value) ? value : fallback;
}

template <std::floating_point T> [[nodiscard]] constexpr T flushDenormal(T value) noexcept {
    return std::abs(value) < std::numeric_limits<T>::min() ? T{} : value;
}

} // namespace echotroph
