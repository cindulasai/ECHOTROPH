#include "organisms/OrganismRack.h"

#include "core/Windows.h"

#include <algorithm>

namespace echotroph {

bool OrganismRack::prepare(double sampleRate, std::size_t maximumDelay) {
    weave_.prepare(sampleRate);
    murmur_.prepare(sampleRate);
    graft_.prepare(sampleRate);
    const auto tideCapacity =
        std::min(maximumDelay, static_cast<std::size_t>(sampleRate * 0.6) + 8);
    const auto bloomCapacity =
        std::min(maximumDelay, static_cast<std::size_t>(sampleRate * 0.3) + 8);
    if (!tide_.prepare(sampleRate, tideCapacity) || !bloom_.prepare(sampleRate, bloomCapacity))
        return false;
    transitionSamples_ = std::max(1, static_cast<int>(sampleRate * 0.05));
    reset();
    return true;
}

std::size_t OrganismRack::allocatedDelayBytes() const noexcept {
    return tide_.allocatedDelayBytes() + bloom_.allocatedDelayBytes();
}

void OrganismRack::reset() noexcept {
    weave_.reset();
    murmur_.reset();
    graft_.reset();
    tide_.reset();
    bloom_.reset();
    current_ = previous_ = OrganismId::weave;
    transitionRemaining_ = 0;
}

AudioFrame OrganismRack::processOne(OrganismId id, AudioFrame live,
                                    const OrganismContext& context) noexcept {
    switch (id) {
    case OrganismId::weave: return weave_.process(live, context);
    case OrganismId::murmur: return murmur_.process(live, context);
    case OrganismId::graft: return graft_.process(live, context);
    case OrganismId::tide: return tide_.process(live, context);
    case OrganismId::bloom: return bloom_.process(live, context);
    }
    return {};
}

AudioFrame OrganismRack::process(AudioFrame live, const LivingMemory& memory,
                                 const Parameters& parameters, std::int64_t sample,
                                 std::uint64_t seed) noexcept {
    if (parameters.organism != current_) {
        previous_ = current_;
        current_ = parameters.organism;
        transitionRemaining_ = transitionSamples_;
    }
    const OrganismContext context{memory, parameters, sample, seed};
    const auto current = processOne(current_, live, context);
    if (transitionRemaining_ <= 0) return current;
    const auto previous = processOne(previous_, live, context);
    const auto phase =
        1.0F - static_cast<float>(transitionRemaining_) / static_cast<float>(transitionSamples_);
    const auto gains = equalPower(phase);
    --transitionRemaining_;
    return {previous.left * gains.first + current.left * gains.second,
            previous.right * gains.first + current.right * gains.second};
}

} // namespace echotroph
