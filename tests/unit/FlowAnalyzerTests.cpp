#include "analysis/FlowAnalyzer.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("flow analyzer accepts sharp change without requiring it", "[analysis]") {
    echotroph::FlowAnalyzer analyzer;
    analyzer.prepare(1'000.0, 25, 200);
    for (int i = 0; i < 100; ++i)
        (void)analyzer.process(0.0F, i);

    bool accepted = false;
    for (int i = 100; i < 150; ++i)
        accepted = analyzer.process(0.8F, i).opportunity || accepted;
    REQUIRE(accepted);
}

TEST_CASE("flow analyzer refreshes steady valid sound by continuity deadline", "[analysis][lyra]") {
    echotroph::FlowAnalyzer analyzer;
    analyzer.prepare(1'000.0, 25, 200);
    int opportunities = 0;
    for (int i = 0; i < 1'000; ++i) {
        const auto value = 0.2F + static_cast<float>(i % 31) * 0.0001F;
        opportunities += analyzer.process(value, i).opportunity ? 1 : 0;
    }
    REQUIRE(opportunities >= 3);
    REQUIRE(opportunities <= 10);
}

TEST_CASE("flow analyzer does not promote silence", "[analysis]") {
    echotroph::FlowAnalyzer analyzer;
    analyzer.prepare(1'000.0, 25, 100);
    for (int i = 0; i < 1'000; ++i)
        REQUIRE_FALSE(analyzer.process(0.0F, i).opportunity);
}
