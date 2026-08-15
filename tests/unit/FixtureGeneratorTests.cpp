#include "fixtures/FixtureGenerator.h"

#include <catch2/catch_test_macros.hpp>
#include <cmath>

TEST_CASE("analytic fixture generator is deterministic and finite", "[fixtures]") {
    echotroph::FixtureGenerator generator(48'000.0, 42);
    for (std::int64_t sample = 0; sample < 48'000; sample += 137) {
        const auto a = generator.sample(echotroph::FixtureKind::sustainedLyraLike, sample);
        const auto b = generator.sample(echotroph::FixtureKind::sustainedLyraLike, sample);
        REQUIRE(a.left == b.left);
        REQUIRE(a.right == b.right);
        REQUIRE(std::isfinite(a.left));
        REQUIRE(std::abs(a.left) <= 0.9F);
    }
    REQUIRE(generator.sample(echotroph::FixtureKind::impulse, 0).left == 0.8F);
    REQUIRE(generator.sample(echotroph::FixtureKind::impulse, 1).left == 0.0F);
}
