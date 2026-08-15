#include "organisms/Murmur.h"

#include "core/KeyedRandom.h"
#include "core/Windows.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

void Murmur::prepare(double sampleRate) noexcept {
    sampleRate_ = sampleRate;
    reset();
}
void Murmur::reset() noexcept {
    grains_.fill({});
    nextSpawn_ = 0;
    grainId_ = 0;
}

AudioFrame Murmur::process(AudioFrame live, const OrganismContext& c) noexcept {
    const auto& p = c.parameters;
    if (c.sample >= nextSpawn_) {
        auto* target = &grains_[grainId_ % grains_.size()];
        const auto selection = c.memory.query({p.memory, p.temper, c.seed + grainId_}, c.sample);
        target->active = selection.has_value();
        target->start = c.sample;
        target->anchor = selection.has_value() ? selection->anchor : c.sample;
        target->duration = std::max(16, static_cast<int>(sampleRate_ * (0.018 + p.time * 0.28) *
                                                         (0.58 + p.form * 0.54 + p.regen * 0.92)));
        target->ratio = 1.0F + keyedBipolar({c.seed, 1, grainId_, 0, 2}) * p.temper * 0.22F;
        target->pan = keyedBipolar({c.seed, 1, grainId_, 0, 3}) * (0.18F + p.form * 0.82F);
        ++grainId_;
        const auto rate = 2.0 + static_cast<double>(p.activity) * 58.0;
        nextSpawn_ =
            c.sample + std::max<std::int64_t>(1, static_cast<std::int64_t>(sampleRate_ / rate));
    }

    AudioFrame output{live.left * 0.04F, live.right * 0.04F};
    auto active = 0;
    for (auto& grain : grains_) {
        if (!grain.active) continue;
        const auto age = c.sample - grain.start;
        if (age >= grain.duration) {
            grain.active = false;
            continue;
        }
        const auto phase = static_cast<float>(age) / static_cast<float>(grain.duration);
        const auto readAbsolute =
            static_cast<double>(grain.anchor) + static_cast<double>(age) * grain.ratio;
        const auto delay =
            static_cast<float>(std::max(0.0, static_cast<double>(c.sample) - readAbsolute));
        const auto tap = c.memory.readDelay(delay);
        const auto window = std::pow(sqrtHann(phase), 0.7F + (1.0F - p.form) * 0.9F);
        const auto level = 0.11F + p.regen * 0.09F;
        output.left += tap.left * window * (0.5F - 0.35F * grain.pan) * level;
        output.right += tap.right * window * (0.5F + 0.35F * grain.pan) * level;
        ++active;
    }
    if (active > 8) {
        const auto scale = std::sqrt(8.0F / static_cast<float>(active));
        output.left *= scale;
        output.right *= scale;
    }
    return output;
}

} // namespace echotroph
