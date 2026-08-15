#pragma once

#include "core/AudioFrame.h"
#include "engine/Parameters.h"
#include "memory/LivingMemory.h"

#include <cstddef>
#include <cstdint>

namespace echotroph {

struct OrganismContext final {
    const LivingMemory& memory;
    const Parameters& parameters;
    std::int64_t sample;
    std::uint64_t seed;
};

} // namespace echotroph
