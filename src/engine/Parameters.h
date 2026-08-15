#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace echotroph {

enum class OrganismId : std::uint8_t { weave, murmur, graft, tide, bloom };
enum class PitchRelation : std::uint8_t { follow, ratio, scale, free };
enum class TrailMode : std::uint8_t { trails, cut };

enum class ParameterId : std::uint8_t {
    organism,
    memory,
    temper,
    activity,
    form,
    time,
    regen,
    space,
    mix,
    inputTrim,
    outputTrim,
    hold,
    sync,
    pitchRelation,
    trailMode,
    bypass,
    count
};

struct ParameterDescriptor final {
    ParameterId id;
    std::string_view stableId;
    std::string_view name;
    std::string_view unit;
    float defaultNormalized;
    bool discrete;
};

struct Parameters final {
    OrganismId organism{OrganismId::weave};
    float memory{0.35F};
    float temper{0.28F};
    float activity{0.42F};
    float form{0.50F};
    float time{0.44F};
    float regen{0.30F};
    float space{0.55F};
    float mix{0.50F};
    float inputTrim{0.5F};
    float outputTrim{2.0F / 3.0F};
    bool hold{};
    bool sync{};
    PitchRelation pitchRelation{PitchRelation::follow};
    TrailMode trailMode{TrailMode::trails};
    bool bypass{};
};

[[nodiscard]] std::span<const ParameterDescriptor> parameterDescriptors() noexcept;
[[nodiscard]] Parameters defaultParameters() noexcept;
void applyParameter(Parameters& parameters, ParameterId id, float normalized) noexcept;
[[nodiscard]] float parameterValue(const Parameters& parameters, ParameterId id) noexcept;

} // namespace echotroph
