#include "organisms/Weave.h"

#include "core/KeyedRandom.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

void Weave::prepare(double sampleRate) noexcept {
    sampleRate_ = sampleRate;
    reset();
}
void Weave::reset() noexcept {
    delays_.fill(1.0F);
    nextRetarget_ = 0;
}

AudioFrame Weave::process(AudioFrame live, const OrganismContext& c) noexcept {
    const auto& p = c.parameters;
    if (c.sample >= nextRetarget_) {
        const auto selection = c.memory.query({p.memory, p.temper, c.seed}, c.sample);
        const auto anchorDelay =
            selection.has_value()
                ? static_cast<float>(std::max<std::int64_t>(1, c.sample - selection->anchor))
                : static_cast<float>(sampleRate_ * 0.02);
        const auto base = static_cast<float>(sampleRate_ * (0.02 + p.time * p.time * 0.45));
        const auto anchorBlend = 0.28F + p.form * 0.62F;
        const auto persistence = p.regen * 0.72F;
        for (std::size_t i = 0; i < delays_.size(); ++i) {
            const auto variation =
                0.84F + (static_cast<float>(i) - 3.5F) * (0.025F + p.form * 0.085F) +
                keyedBipolar({c.seed, 0, static_cast<std::uint64_t>(c.sample), i, 1}) * p.temper *
                    0.06F;
            const auto target =
                std::max(1.0F, anchorBlend * anchorDelay + (1.0F - anchorBlend) * base * variation);
            delays_[i] = delays_[i] * persistence + target * (1.0F - persistence);
        }
        nextRetarget_ =
            c.sample + static_cast<std::int64_t>(
                           sampleRate_ * (0.05 + 0.3 * (1.0 - p.activity) + 0.18 * p.regen));
    }

    AudioFrame output{live.left * 0.08F, live.right * 0.08F};
    const auto count = static_cast<std::size_t>(2 + std::lround(p.activity * 6.0F));
    for (std::size_t i = 0; i < std::min(count, delays_.size()); ++i) {
        const auto drift = std::sin(static_cast<double>(c.sample) *
                                    (0.00013 + 0.000017 * static_cast<double>(i))) *
                           p.temper * static_cast<float>(sampleRate_ * 0.002);
        const auto tap = c.memory.readDelay(std::max(1.0F, delays_[i] + static_cast<float>(drift)));
        const auto pan = ((static_cast<float>(i) / 7.0F) * 2.0F - 1.0F) * (0.22F + p.form * 0.78F);
        const auto level = (0.36F + p.regen * 0.34F) / static_cast<float>(count);
        output.left += tap.left * (0.5F - 0.34F * pan) * level;
        output.right += tap.right * (0.5F + 0.34F * pan) * level;
    }
    return output;
}

} // namespace echotroph
