#include "core/Filters.h"
#include "core/FractionalDelay.h"
#include "core/Smoother.h"
#include "core/Windows.h"

#include <array>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

using Catch::Approx;

TEST_CASE("equal-power crossfade keeps squared energy constant", "[core][dsp]") {
    for (int i = 0; i <= 100; ++i) {
        const auto gains = echotroph::equalPower(static_cast<float>(i) / 100.0F);
        REQUIRE(gains.first * gains.first + gains.second * gains.second ==
                Approx(1.0F).margin(1.0e-6F));
    }
}

TEST_CASE("linear smoother reaches target in the declared samples", "[core][dsp]") {
    echotroph::LinearSmoother smoother;
    smoother.reset(0.0F);
    smoother.setTarget(1.0F, 4);
    REQUIRE(smoother.next() == Approx(0.25F));
    REQUIRE(smoother.next() == Approx(0.5F));
    REQUIRE(smoother.next() == Approx(0.75F));
    REQUIRE(smoother.next() == Approx(1.0F));
    REQUIRE(smoother.next() == Approx(1.0F));
}

TEST_CASE("fractional delay follows the newest-sample convention", "[core][dsp]") {
    echotroph::FractionalDelay delay;
    REQUIRE(delay.prepare(16));
    for (int i = 0; i < 8; ++i)
        delay.push(static_cast<float>(i));

    REQUIRE(delay.read(0.0F) == Approx(7.0F));
    REQUIRE(delay.read(1.0F) == Approx(6.0F));
    REQUIRE(delay.read(1.5F) == Approx(5.5F).margin(0.02F));
    REQUIRE(std::isfinite(delay.read(15.0F)));
}

TEST_CASE("DC blocker rejects steady offset", "[core][dsp]") {
    echotroph::DcBlocker filter;
    filter.prepare(48'000.0, 10.0);
    float output = 0.0F;
    for (int i = 0; i < 48'000; ++i)
        output = filter.process(0.5F);
    REQUIRE(std::abs(output) < 1.0e-3F);
}
