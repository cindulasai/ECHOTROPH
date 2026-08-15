#include "memory/LivingTape.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <limits>

using Catch::Approx;

TEST_CASE("living tape exposes only pushed current and past samples", "[memory][causality]") {
    echotroph::LivingTape tape;
    REQUIRE(tape.prepare(8));
    REQUIRE_FALSE(tape.readAbsolute(0).has_value());

    tape.push({1.0F, -1.0F});
    REQUIRE(tape.newestIndex() == 0);
    REQUIRE(tape.readAbsolute(0)->left == Approx(1.0F));
    REQUIRE_FALSE(tape.readAbsolute(1).has_value());

    tape.push({2.0F, -2.0F});
    REQUIRE(tape.readDelay(0.0F).left == Approx(2.0F));
    REQUIRE(tape.readDelay(1.0F).left == Approx(1.0F));
}

TEST_CASE("living tape preserves absolute identity across wrap", "[memory]") {
    echotroph::LivingTape tape;
    REQUIRE(tape.prepare(4));
    for (int i = 0; i < 7; ++i)
        tape.push({static_cast<float>(i), 0.0F});

    REQUIRE(tape.oldestIndex() == 3);
    REQUIRE(tape.newestIndex() == 6);
    REQUIRE_FALSE(tape.readAbsolute(2).has_value());
    REQUIRE(tape.readAbsolute(3)->left == Approx(3.0F));
    REQUIRE(tape.readAbsolute(6)->left == Approx(6.0F));
}

TEST_CASE("living tape sanitizes invalid input before storage", "[memory][finite]") {
    echotroph::LivingTape tape;
    REQUIRE(tape.prepare(4));
    tape.push({std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()});
    const auto value = tape.readDelay(0.0F);
    REQUIRE(value.left == 0.0F);
    REQUIRE(value.right == 0.0F);
}
