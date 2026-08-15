#pragma once

#include <array>
#include <bit>
#include <cstdint>

namespace echotroph {

struct RandomKey final {
    std::uint64_t seed{};
    std::uint64_t organism{};
    std::uint64_t event{};
    std::uint64_t voice{};
    std::uint64_t property{};
};

[[nodiscard]] constexpr std::uint64_t mix64(std::uint64_t value) noexcept {
    value += 0x9e3779b97f4a7c15ULL;
    value = (value ^ (value >> 30U)) * 0xbf58476d1ce4e5b9ULL;
    value = (value ^ (value >> 27U)) * 0x94d049bb133111ebULL;
    return value ^ (value >> 31U);
}

[[nodiscard]] constexpr std::uint64_t keyedBits(const RandomKey& key) noexcept {
    auto value = mix64(key.seed);
    value = mix64(value ^ std::rotl(key.organism, 7));
    value = mix64(value ^ std::rotl(key.event, 19));
    value = mix64(value ^ std::rotl(key.voice, 37));
    return mix64(value ^ std::rotl(key.property, 53));
}

[[nodiscard]] constexpr float keyedUnitFloat(const RandomKey& key) noexcept {
    const auto mantissa = static_cast<std::uint32_t>(keyedBits(key) >> 40U);
    return static_cast<float>(mantissa) * (1.0F / 16'777'216.0F);
}

[[nodiscard]] constexpr float keyedBipolar(const RandomKey& key) noexcept {
    return keyedUnitFloat(key) * 2.0F - 1.0F;
}

} // namespace echotroph
