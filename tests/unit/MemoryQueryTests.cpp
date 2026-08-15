#include "memory/LivingMemory.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE("living memory selects recent or deep nodes deterministically", "[memory][query]") {
    echotroph::LivingMemory memory;
    REQUIRE(memory.prepare(1'000.0, 2'000));
    for (int i = 0; i < 1'500; ++i) {
        const auto source = i < 500 ? 0.1F : (i < 1'000 ? 0.5F : -0.3F);
        memory.push({source, source}, i);
    }

    REQUIRE(memory.nodeCount() >= 3);
    const echotroph::MemoryQuery recent{.depth = 0.0F, .temper = 0.0F, .seed = 77};
    const echotroph::MemoryQuery deep{.depth = 1.0F, .temper = 0.0F, .seed = 77};
    const auto recentResult = memory.query(recent, 1'500);
    const auto recentAgain = memory.query(recent, 1'500);
    const auto deepResult = memory.query(deep, 1'500);
    REQUIRE(recentResult.has_value());
    REQUIRE(deepResult.has_value());
    REQUIRE(recentResult->anchor == recentAgain->anchor);
    REQUIRE(recentResult->anchor >= deepResult->anchor);
}

TEST_CASE("living memory hold freezes and releases selection", "[memory][hold]") {
    echotroph::LivingMemory memory;
    REQUIRE(memory.prepare(1'000.0, 2'000));
    for (int i = 0; i < 600; ++i)
        memory.push({0.2F, 0.2F}, i);

    const echotroph::MemoryQuery useful{.depth = 0.75F, .temper = 0.0F, .seed = 5};
    const auto expected = memory.query(useful, 600);
    memory.setHold(true, useful, 600);
    const auto held = memory.query({.depth = 0.5F, .temper = 0.5F, .seed = 5}, 600);
    for (int i = 600; i < 1'200; ++i)
        memory.push({-0.6F, -0.6F}, i);
    const auto stillHeld = memory.query({.depth = 0.0F, .temper = 1.0F, .seed = 999}, 1'200);
    REQUIRE(expected.has_value());
    REQUIRE(held.has_value());
    REQUIRE(held->anchor == expected->anchor);
    REQUIRE(stillHeld->anchor == held->anchor);
    memory.setHold(false, useful, 1'200);
    const auto released = memory.query({.depth = 0.0F, .temper = 0.0F, .seed = 5}, 1'200);
    REQUIRE(released.has_value());
    REQUIRE(released->anchor >= held->anchor);
}

TEST_CASE("held audio remains readable after the rolling tape wraps", "[memory][hold][pin]") {
    echotroph::LivingMemory memory;
    REQUIRE(memory.prepare(1'000.0, 2'000));
    for (int sample = 0; sample < 1'500; ++sample) {
        const auto value = sample < 500 ? 0.1F : (sample < 1'000 ? 0.7F : -0.35F);
        memory.push({value, value}, sample);
    }

    const echotroph::MemoryQuery useful{.depth = 0.55F, .temper = 0.0F, .seed = 19};
    memory.setHold(true, useful, 1'500);
    const auto selection = memory.query(useful, 1'500);
    REQUIRE(selection.has_value());
    const auto initialDelay = static_cast<float>(1'499 - selection->anchor);
    const auto beforeWrap = memory.readDelay(initialDelay);

    for (int sample = 1'500; sample < 4'000; ++sample)
        memory.push({-0.75F, -0.75F}, sample);

    const auto afterWrap = memory.readDelay(static_cast<float>(3'999 - selection->anchor));
    REQUIRE(afterWrap.left == Catch::Approx(beforeWrap.left).margin(0.02F));
    REQUIRE(afterWrap.right == Catch::Approx(beforeWrap.right).margin(0.02F));
}
