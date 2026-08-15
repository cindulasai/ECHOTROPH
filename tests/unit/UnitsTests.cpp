#include "core/Finite.h"
#include "core/Units.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <limits>

using Catch::Approx;

TEST_CASE("strong audio units convert explicitly", "[core][units]") {
    using namespace echotroph;
    REQUIRE(toSamples(Seconds{0.5}, 48'000.0).value == 24'000);
    REQUIRE(toSeconds(Samples{4'800}, 48'000.0).value == Approx(0.1));
    REQUIRE(centsToRatio(Cents{1'200.0}).value == Approx(2.0));
    REQUIRE(decibelsToGain(Decibels{-6.020599913}).value == Approx(0.5).epsilon(1.0e-6));
}

TEST_CASE("finite sanitization prevents invalid audio propagation", "[core][finite]") {
    using echotroph::sanitizeFinite;
    REQUIRE(sanitizeFinite(0.25F) == Approx(0.25F));
    REQUIRE(sanitizeFinite(std::numeric_limits<float>::infinity()) == 0.0F);
    REQUIRE(sanitizeFinite(-std::numeric_limits<float>::infinity()) == 0.0F);
    REQUIRE(sanitizeFinite(std::numeric_limits<float>::quiet_NaN()) == 0.0F);
}

TEST_CASE("normalized values clamp at the public boundary", "[core][units]") {
    using echotroph::Normalized;
    REQUIRE(Normalized::clamped(-1.0F).value == 0.0F);
    REQUIRE(Normalized::clamped(0.4F).value == Approx(0.4F));
    REQUIRE(Normalized::clamped(2.0F).value == 1.0F);
    REQUIRE(Normalized::clamped(std::numeric_limits<float>::quiet_NaN()).value == 0.0F);
}
