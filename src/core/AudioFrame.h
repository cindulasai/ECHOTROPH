#pragma once

#include "core/Finite.h"

namespace echotroph {

struct AudioFrame final {
    float left{};
    float right{};
};

[[nodiscard]] constexpr AudioFrame sanitized(AudioFrame frame) noexcept {
    return {sanitizeFinite(frame.left), sanitizeFinite(frame.right)};
}

[[nodiscard]] constexpr float mono(AudioFrame frame) noexcept {
    return 0.5F * (frame.left + frame.right);
}

} // namespace echotroph
