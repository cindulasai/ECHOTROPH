#pragma once

#include <string_view>

namespace echotroph {

struct Version final {
    int major;
    int minor;
    int patch;
};

[[nodiscard]] constexpr Version version() noexcept {
    return {ECHOTROPH_VERSION_MAJOR, ECHOTROPH_VERSION_MINOR, ECHOTROPH_VERSION_PATCH};
}

[[nodiscard]] std::string_view versionString() noexcept;

} // namespace echotroph
