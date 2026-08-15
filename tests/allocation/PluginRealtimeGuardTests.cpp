#include "plugin/PluginProcessor.h"

#include <catch2/catch_test_macros.hpp>
#include <cstddef>
#include <cstdlib>
#include <juce_audio_processors/juce_audio_processors.h>
#include <new>

namespace {

thread_local bool allocationGuardActive = false;
thread_local std::size_t guardedAllocations = 0;

void* allocate(std::size_t size) {
    if (allocationGuardActive) ++guardedAllocations;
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

TEST_CASE("VST3 processor wrapper does not allocate while rendering",
          "[plugin][realtime][allocation]") {
    constexpr auto blockSize = 512;
    echotroph::PluginProcessor processor;
    processor.setPlayConfigDetails(2, 2, 48'000.0, blockSize);
    processor.prepareToPlay(48'000.0, blockSize);
    juce::AudioBuffer<float> audio(2, blockSize);
    juce::MidiBuffer midi;
    audio.clear();
    processor.processBlock(audio, midi);

    std::size_t allocations = 0;
    {
        ScopedAllocationGuard guard;
        processor.processBlock(audio, midi);
        allocations = guard.count();
    }
    REQUIRE(allocations == 0);
}
