#pragma once

#include "analysis/FlowAnalyzer.h"
#include "core/AudioFrame.h"
#include "memory/LivingTape.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace echotroph {

struct MemoryNode final {
    std::uint64_t id{};
    std::int64_t anchor{};
    float level{};
    float salience{};
};

struct MemoryQuery final {
    float depth{};
    float temper{};
    std::uint64_t seed{};
};

struct MemorySelection final {
    std::uint64_t nodeId{};
    std::int64_t anchor{};
};

class LivingMemory final {
  public:
    static constexpr std::size_t maximumNodes = 512;

    [[nodiscard]] bool prepare(double sampleRate, std::size_t tapeSamples);
    void reset() noexcept;
    void push(AudioFrame frame, std::int64_t absoluteSample) noexcept;
    [[nodiscard]] std::optional<MemorySelection> query(const MemoryQuery& query,
                                                       std::int64_t now) const noexcept;
    void setHold(bool held, const MemoryQuery& query, std::int64_t now) noexcept;
    [[nodiscard]] AudioFrame readDelay(float delaySamples) const noexcept;
    [[nodiscard]] std::size_t nodeCount() const noexcept { return nodeCount_; }
    [[nodiscard]] const LivingTape& tape() const noexcept { return tape_; }
    [[nodiscard]] std::size_t allocatedAudioBytes() const noexcept {
        return (tape_.capacity() * 2 + pinLeft_.capacity() + pinRight_.capacity()) * sizeof(float);
    }

  private:
    [[nodiscard]] const MemoryNode* nodeAtAge(std::size_t age) const noexcept;
    [[nodiscard]] std::optional<MemorySelection> select(const MemoryQuery& query,
                                                        std::int64_t now) const noexcept;
    void captureHeldAudio() noexcept;
    [[nodiscard]] AudioFrame readPin(double position) const noexcept;

    LivingTape tape_;
    FlowAnalyzer analyzer_;
    std::array<MemoryNode, maximumNodes> nodes_{};
    std::size_t nextNode_{};
    std::size_t nodeCount_{};
    std::uint64_t nextId_{1};
    bool hold_{};
    std::optional<MemorySelection> held_;
    std::vector<float> pinLeft_;
    std::vector<float> pinRight_;
    std::size_t pinLength_{};
    std::int64_t pinStart_{};
};

} // namespace echotroph
