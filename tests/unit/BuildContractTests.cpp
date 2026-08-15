#include "core/Version.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("project publishes one semantic version", "[build]") {
    const auto value = echotroph::version();
    REQUIRE(value.major == 0);
    REQUIRE(value.minor == 1);
    REQUIRE(value.patch == 0);
    REQUIRE(echotroph::versionString().compare("0.1.0") == 0);
}

#if defined(JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED) || defined(JUCE_MODULE_AVAILABLE_juce_core)
#error "The pure ECHOTROPH core target must not expose JUCE"
#endif
