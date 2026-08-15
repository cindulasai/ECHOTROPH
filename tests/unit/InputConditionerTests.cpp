#include "engine/InputConditioner.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <limits>

using Catch::Approx;

TEST_CASE("input conditioner maps default trim to unity and sanitizes", "[engine][input]") {
    echotroph::InputConditioner input;
    input.prepare(48'000.0);
    input.setTrimNormalized(0.5F);
    auto frame = input.process({0.25F, -0.25F});
    REQUIRE(frame.left == Approx(0.25F).margin(0.001F));
    REQUIRE(frame.right == Approx(-0.25F).margin(0.001F));

    frame = input.process(
        {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()});
    REQUIRE(std::isfinite(frame.left));
    REQUIRE(std::isfinite(frame.right));
    REQUIRE(input.invalidSamples() == 2);
}

TEST_CASE("input conditioner removes persistent DC", "[engine][input]") {
    echotroph::InputConditioner input;
    input.prepare(48'000.0);
    echotroph::AudioFrame frame{};
    for (int i = 0; i < 96'000; ++i)
        frame = input.process({0.4F, 0.4F});
    REQUIRE(std::abs(frame.left) < 1.0e-3F);
    REQUIRE(std::abs(frame.right) < 1.0e-3F);
}
