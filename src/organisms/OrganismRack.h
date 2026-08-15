#pragma once

#include "organisms/Bloom.h"
#include "organisms/Graft.h"
#include "organisms/Murmur.h"
#include "organisms/Tide.h"
#include "organisms/Weave.h"

namespace echotroph {

class OrganismRack final {
  public:
    [[nodiscard]] bool prepare(double sampleRate, std::size_t maximumDelay);
    void reset() noexcept;
    [[nodiscard]] AudioFrame process(AudioFrame live, const LivingMemory& memory,
                                     const Parameters& parameters, std::int64_t sample,
                                     std::uint64_t seed) noexcept;
    [[nodiscard]] std::size_t allocatedDelayBytes() const noexcept;

  private:
    [[nodiscard]] AudioFrame processOne(OrganismId id, AudioFrame live,
                                        const OrganismContext& context) noexcept;

    Weave weave_;
    Murmur murmur_;
    Graft graft_;
    Tide tide_;
    Bloom bloom_;
    OrganismId current_{OrganismId::weave};
    OrganismId previous_{OrganismId::weave};
    int transitionSamples_{1};
    int transitionRemaining_{};
};

} // namespace echotroph
