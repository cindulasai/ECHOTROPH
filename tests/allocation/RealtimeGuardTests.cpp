#include "engine/EchotrophEngine.h"

#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cstddef>
#include <cstdlib>
#include <new>

namespace {

thread_local bool allocationGuardActive = false;
thread_local std::size_t guardedAllocations = 0;

void recordAllocation() noexcept {
    if (allocationGuardActive) ++guardedAllocations;
}

void* allocate(std::size_t size) {
    recordAllocation();
    if (void* memory = std::malloc(size == 0 ? 1 : size)) return memory;
    throw std::bad_alloc{};
}

class ScopedAllocationGuard final {
  public:
    ScopedAllocationGuard() noexcept {
        guardedAllocations = 0;
        allocationGuardActive = true;
    }

    ~ScopedAllocationGuard() { allocationGuardActive = false; }

    [[nodiscard]] std::size_t count() const noexcept { return guardedAllocations; }
};

} // namespace

void* operator new(std::size_t size) {
    return allocate(size);
}
void* operator new[](std::size_t size) {
    return allocate(size);
}
void operator delete(void* memory) noexcept {
    std::free(memory);
}
void operator delete[](void* memory) noexcept {
    std::free(memory);
}
void operator delete(void* memory, std::size_t) noexcept {
    std::free(memory);
}
void operator delete[](void* memory, std::size_t) noexcept {
    std::free(memory);
}

TEST_CASE("prepared engine does not allocate while processing", "[engine][realtime][allocation]") {
    constexpr std::size_t blockSize = 512;
    echotroph::EchotrophEngine engine;
    REQUIRE(engine.prepare({.sampleRate = 48'000.0,
                            .maximumBlockSize = blockSize,
                            .inputChannels = 2,
                            .outputChannels = 2,
                            .memorySeconds = 2.0}));

    std::array<float, blockSize> inputLeft{};
    std::array<float, blockSize> inputRight{};
    std::array<float, blockSize> outputLeft{};
    std::array<float, blockSize> outputRight{};
    for (std::size_t index = 0; index < blockSize; ++index) {
        inputLeft[index] = static_cast<float>(index) / static_cast<float>(blockSize);
        inputRight[index] = -inputLeft[index];
    }

    engine.process(inputLeft.data(), inputRight.data(), outputLeft.data(), outputRight.data(),
                   blockSize);
    for (std::size_t index = 0; index < echotroph::ParameterTimeline::capacity; ++index) {
        const auto offset = static_cast<std::uint32_t>(blockSize - 1 - index);
        const auto id = static_cast<echotroph::ParameterId>(
            static_cast<std::uint8_t>(echotroph::ParameterId::memory) +
            static_cast<std::uint8_t>(index % 8));
        REQUIRE(engine.addParameterEvent({offset, id, static_cast<float>(index % 101) / 100.0F}));
    }

    std::size_t allocations = 0;
    {
        ScopedAllocationGuard guard;
        for (int organism = 0; organism < 5; ++organism) {
            engine.setParameter(echotroph::ParameterId::organism,
                                static_cast<float>(organism) / 4.0F);
            engine.process(inputLeft.data(), inputRight.data(), outputLeft.data(),
                           outputRight.data(), blockSize);
        }
        allocations = guard.count();
    }

    REQUIRE(allocations == 0);
}
