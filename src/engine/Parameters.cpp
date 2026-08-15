#include "engine/Parameters.h"

#include "core/Finite.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace echotroph {
namespace {

constexpr std::array descriptors{
    ParameterDescriptor{ParameterId::organism, "organism", "Organism", "", 0.0F, true},
    ParameterDescriptor{ParameterId::memory, "memory", "Memory", "", 0.35F, false},
    ParameterDescriptor{ParameterId::temper, "temper", "Temper", "", 0.28F, false},
    ParameterDescriptor{ParameterId::activity, "activity", "Activity", "", 0.42F, false},
    ParameterDescriptor{ParameterId::form, "form", "Form", "", 0.50F, false},
    ParameterDescriptor{ParameterId::time, "time", "Time", "", 0.44F, false},
    ParameterDescriptor{ParameterId::regen, "regen", "Regen", "", 0.30F, false},
    ParameterDescriptor{ParameterId::space, "space", "Space", "", 0.55F, false},
    ParameterDescriptor{ParameterId::mix, "mix", "Mix", "%", 0.50F, false},
    ParameterDescriptor{ParameterId::inputTrim, "input_trim_db", "Input", "dB", 0.50F, false},
    ParameterDescriptor{ParameterId::outputTrim, "output_trim_db", "Output", "dB", 2.0F / 3.0F,
                        false},
    ParameterDescriptor{ParameterId::hold, "hold", "Hold", "", 0.0F, true},
    ParameterDescriptor{ParameterId::sync, "sync", "Sync", "", 0.0F, true},
    ParameterDescriptor{ParameterId::pitchRelation, "pitch_relation", "Pitch", "", 0.0F, true},
    ParameterDescriptor{ParameterId::trailMode, "trail_mode", "Trails", "", 0.0F, true},
    ParameterDescriptor{ParameterId::bypass, "bypass", "Bypass", "", 0.0F, true},
};

[[nodiscard]] float clamp(float value) noexcept {
    return std::clamp(sanitizeFinite(value), 0.0F, 1.0F);
}

template <typename Enum> [[nodiscard]] Enum choice(float value, int maximum) noexcept {
    const auto index = static_cast<int>(std::lround(clamp(value) * static_cast<float>(maximum)));
    return static_cast<Enum>(std::clamp(index, 0, maximum));
}

} // namespace

std::span<const ParameterDescriptor> parameterDescriptors() noexcept {
    return descriptors;
}
Parameters defaultParameters() noexcept {
    return {};
}

void applyParameter(Parameters& p, ParameterId id, float value) noexcept {
    value = clamp(value);
    switch (id) {
    case ParameterId::organism: p.organism = choice<OrganismId>(value, 4); break;
    case ParameterId::memory: p.memory = value; break;
    case ParameterId::temper: p.temper = value; break;
    case ParameterId::activity: p.activity = value; break;
    case ParameterId::form: p.form = value; break;
    case ParameterId::time: p.time = value; break;
    case ParameterId::regen: p.regen = value; break;
    case ParameterId::space: p.space = value; break;
    case ParameterId::mix: p.mix = value; break;
    case ParameterId::inputTrim: p.inputTrim = value; break;
    case ParameterId::outputTrim: p.outputTrim = value; break;
    case ParameterId::hold: p.hold = value >= 0.5F; break;
    case ParameterId::sync: p.sync = value >= 0.5F; break;
    case ParameterId::pitchRelation: p.pitchRelation = choice<PitchRelation>(value, 3); break;
    case ParameterId::trailMode: p.trailMode = choice<TrailMode>(value, 1); break;
    case ParameterId::bypass: p.bypass = value >= 0.5F; break;
    case ParameterId::count: break;
    }
}

float parameterValue(const Parameters& p, ParameterId id) noexcept {
    switch (id) {
    case ParameterId::organism: return static_cast<float>(p.organism) / 4.0F;
    case ParameterId::memory: return p.memory;
    case ParameterId::temper: return p.temper;
    case ParameterId::activity: return p.activity;
    case ParameterId::form: return p.form;
    case ParameterId::time: return p.time;
    case ParameterId::regen: return p.regen;
    case ParameterId::space: return p.space;
    case ParameterId::mix: return p.mix;
    case ParameterId::inputTrim: return p.inputTrim;
    case ParameterId::outputTrim: return p.outputTrim;
    case ParameterId::hold: return p.hold ? 1.0F : 0.0F;
    case ParameterId::sync: return p.sync ? 1.0F : 0.0F;
    case ParameterId::pitchRelation: return static_cast<float>(p.pitchRelation) / 3.0F;
    case ParameterId::trailMode: return static_cast<float>(p.trailMode);
    case ParameterId::bypass: return p.bypass ? 1.0F : 0.0F;
    case ParameterId::count: return 0.0F;
    }
    return 0.0F;
}

} // namespace echotroph
