#include "organisms/Graft.h"

#include "core/KeyedRandom.h"
#include "core/Windows.h"

#include <algorithm>

namespace echotroph {

void Graft::prepare(double sampleRate) noexcept {
    sampleRate_ = sampleRate;
    reset();
}
void Graft::reset() noexcept {
    anchor_ = segmentStart_ = 0;
    segmentLength_ = 1;
}

AudioFrame Graft::process(AudioFrame live, const OrganismContext& c) noexcept {
    if (c.sample >= segmentStart_ + segmentLength_) {
        if (const auto selection =
                c.memory.query({c.parameters.memory, c.parameters.temper, c.seed}, c.sample)) {
            const auto wander = static_cast<std::int64_t>(
                keyedBipolar({c.seed, 2, static_cast<std::uint64_t>(c.sample), 0, 1}) *
                c.parameters.temper * static_cast<float>(sampleRate_ * 0.12));
            anchor_ = std::clamp(selection->anchor + wander, c.memory.tape().oldestIndex(),
                                 c.memory.tape().newestIndex());
        }
        segmentStart_ = c.sample;
        const auto persistence = 0.58 + static_cast<double>(c.parameters.regen) * 1.5;
        const auto articulation = 1.22 - static_cast<double>(c.parameters.activity) * 0.88;
        segmentLength_ = std::max<std::int64_t>(
            16, static_cast<std::int64_t>(sampleRate_ * (0.035 + c.parameters.time * 0.58) *
                                          persistence * articulation));
    }
    const auto age = c.sample - segmentStart_;
    const auto read = anchor_ + age;
    const auto delay = static_cast<float>(std::max<std::int64_t>(0, c.sample - read));
    auto donor = c.memory.readDelay(delay);
    const auto seamSamples =
        std::max<std::int64_t>(8, static_cast<std::int64_t>(sampleRate_ * 0.02));
    const auto seam = std::min(1.0F, static_cast<float>(age) / static_cast<float>(seamSamples));
    const auto graftDepth = std::clamp(0.18F + c.parameters.form * 0.82F, 0.0F, 1.0F);
    const auto gains = equalPower(seam * graftDepth);
    donor.left = 0.8F * donor.left + 0.2F * donor.right;
    donor.right = 0.8F * donor.right - 0.2F * donor.left;
    const auto donorLevel = 0.7F + c.parameters.regen * 0.3F;
    return {live.left * gains.first + donor.left * gains.second * donorLevel,
            live.right * gains.first + donor.right * gains.second * donorLevel};
}

} // namespace echotroph
