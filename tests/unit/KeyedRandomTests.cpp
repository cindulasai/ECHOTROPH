#include "core/KeyedRandom.h"
#include "core/LatticeNoise.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;

TEST_CASE("keyed random values repeat without call-order state", "[core][random]") {
    const echotroph::RandomKey key{42, 3, 9, 2, 7};
    const auto first = echotroph::keyedUnitFloat(key);
    (void)echotroph::keyedUnitFloat({99, 1, 2, 3, 4});
    const auto second = echotroph::keyedUnitFloat(key);
    REQUIRE(first == second);
    REQUIRE(first >= 0.0F);
    REQUIRE(first < 1.0F);
    REQUIRE(echotroph::keyedUnitFloat({42, 3, 9, 2, 8}) != first);
}

TEST_CASE("absolute-time lattice noise is bounded and continuous", "[core][random]") {
    echotroph::LatticeNoise noise{{123, 1, 0, 0, 17}, 480};
    auto previous = noise.valueAt(0);
    REQUIRE(previous >= -1.0F);
    REQUIRE(previous <= 1.0F);
    for (std::int64_t sample = 1; sample < 4'800; ++sample) {
        const auto value = noise.valueAt(sample);
        REQUIRE(value >= -1.0F);
        REQUIRE(value <= 1.0F);
        REQUIRE(std::abs(value - previous) < 0.02F);
        previous = value;
    }
    REQUIRE(noise.valueAt(777) == Approx(noise.valueAt(777)));
}
