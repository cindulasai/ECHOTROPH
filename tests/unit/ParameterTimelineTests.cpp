#include "engine/ParameterTimeline.h"
#include "engine/Parameters.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;

TEST_CASE("parameter descriptors publish stable identities and defaults", "[parameters]") {
    const auto descriptors = echotroph::parameterDescriptors();
    REQUIRE(descriptors.size() == 16);
    REQUIRE(descriptors[0].stableId.compare("organism") == 0);
    REQUIRE(descriptors[1].stableId.compare("memory") == 0);
    REQUIRE(descriptors[8].stableId.compare("mix") == 0);
    REQUIRE(echotroph::defaultParameters().mix == Approx(0.5F));
    REQUIRE(echotroph::defaultParameters().pitchRelation == echotroph::PitchRelation::follow);
}

TEST_CASE("parameter timeline orders offsets and coalesces exact duplicates", "[parameters]") {
    echotroph::ParameterTimeline timeline;
    REQUIRE(timeline.add({7, echotroph::ParameterId::mix, 0.2F}));
    REQUIRE(timeline.add({2, echotroph::ParameterId::activity, 0.8F}));
    REQUIRE(timeline.add({7, echotroph::ParameterId::mix, 0.9F}));
    timeline.prepareBlock(16);

    echotroph::ParameterEvent event{};
    REQUIRE_FALSE(timeline.popAt(0, event));
    REQUIRE(timeline.popAt(2, event));
    REQUIRE(event.id == echotroph::ParameterId::activity);
    REQUIRE(event.normalized == Approx(0.8F));
    REQUIRE(timeline.popAt(7, event));
    REQUIRE(event.id == echotroph::ParameterId::mix);
    REQUIRE(event.normalized == Approx(0.9F));
    REQUIRE_FALSE(timeline.popAt(7, event));
}

TEST_CASE("parameter application clamps values and maps discrete choices", "[parameters]") {
    auto values = echotroph::defaultParameters();
    echotroph::applyParameter(values, echotroph::ParameterId::memory, 2.0F);
    echotroph::applyParameter(values, echotroph::ParameterId::organism, 1.0F);
    echotroph::applyParameter(values, echotroph::ParameterId::pitchRelation, 0.34F);
    REQUIRE(values.memory == 1.0F);
    REQUIRE(values.organism == echotroph::OrganismId::bloom);
    REQUIRE(values.pitchRelation == echotroph::PitchRelation::ratio);
}
