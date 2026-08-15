#include "engine/StereoSafety.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

using Catch::Approx;

TEST_CASE("stereo safety preserves wet mid when width grows", "[engine][safety]") {
    echotroph::StereoSafety safety;
    safety.prepare(48'000.0);
    const echotroph::AudioFrame wet{0.4F, 0.2F};
    const auto narrow = safety.process({}, wet, 0.0F, 1.0F, 2.0F / 3.0F, false);
    safety.reset();
    const auto wide = safety.process({}, wet, 1.0F, 1.0F, 2.0F / 3.0F, false);
    REQUIRE((wide.left + wide.right) == Approx(narrow.left + narrow.right).margin(1.0e-5F));
}

TEST_CASE("stereo safety bounds extreme finite input and exposes reduction", "[engine][safety]") {
    echotroph::StereoSafety safety;
    safety.prepare(48'000.0);
    echotroph::AudioFrame output{};
    for (int i = 0; i < 2'000; ++i)
        output = safety.process({}, {100.0F, -100.0F}, 1.0F, 1.0F, 1.0F, false);
    REQUIRE(std::isfinite(output.left));
    REQUIRE(std::isfinite(output.right));
    REQUIRE(std::abs(output.left) <= 1.0F);
    REQUIRE(std::abs(output.right) <= 1.0F);
    REQUIRE(safety.gainReductionDb() > 0.0F);
}

TEST_CASE("bypass returns dry signal", "[engine][safety]") {
    echotroph::StereoSafety safety;
    safety.prepare(48'000.0);
    const auto output = safety.process({0.2F, -0.1F}, {0.9F, 0.9F}, 1.0F, 1.0F, 2.0F / 3.0F, true);
    REQUIRE(output.left == Approx(0.2F).margin(0.001F));
    REQUIRE(output.right == Approx(-0.1F).margin(0.001F));
}
