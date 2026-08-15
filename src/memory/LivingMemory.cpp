#include "memory/LivingMemory.h"

#include "core/Finite.h"
#include "core/KeyedRandom.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

bool LivingMemory::prepare(double sampleRate, std::size_t tapeSamples) {
    if (!tape_.prepare(tapeSamples)) return false;
    const auto pinCapacity = std::min(
        tapeSamples, static_cast<std::size_t>(std::max(16.0, std::ceil(sampleRate * 0.25))));
    pinLeft_.assign(pinCapacity, 0.0F);
    pinRight_.assign(pinCapacity, 0.0F);
    const auto refractory = static_cast<std::int64_t>(std::max(1.0, sampleRate * 0.025));
    const auto continuity = static_cast<std::int64_t>(std::max(1.0, sampleRate * 0.2));
    analyzer_.prepare(sampleRate, refractory, continuity);
    reset();
    return true;
}

void LivingMemory::reset() noexcept {
    tape_.reset();
    analyzer_.reset();
    nextNode_ = nodeCount_ = 0;
    nextId_ = 1;
    hold_ = false;
    held_.reset();
    pinLength_ = 0;
    pinStart_ = 0;
}

void LivingMemory::push(AudioFrame frame, std::int64_t absoluteSample) noexcept {
    tape_.push(frame);
    const auto flow = analyzer_.process(mono(frame), absoluteSample);
    if (!flow.opportunity) return;
    nodes_[nextNode_] = {nextId_++, absoluteSample, flow.level, flow.salience};
    nextNode_ = (nextNode_ + 1) % maximumNodes;
    nodeCount_ = std::min(nodeCount_ + 1, maximumNodes);
}

const MemoryNode* LivingMemory::nodeAtAge(std::size_t age) const noexcept {
    if (age >= nodeCount_) return nullptr;
    const auto newestSlot = (nextNode_ + maximumNodes - 1) % maximumNodes;
    return &nodes_[(newestSlot + maximumNodes - age) % maximumNodes];
}

std::optional<MemorySelection> LivingMemory::select(const MemoryQuery& requested,
                                                    std::int64_t) const noexcept {
    if (nodeCount_ == 0) return std::nullopt;
    const auto oldest = tape_.oldestIndex();
    const auto depth = std::clamp(sanitizeFinite(requested.depth), 0.0F, 1.0F);
    const auto temper = std::clamp(sanitizeFinite(requested.temper), 0.0F, 1.0F);

    std::array<const MemoryNode*, 32> candidates{};
    std::size_t count = 0;
    const auto stride = std::max<std::size_t>(1, nodeCount_ / candidates.size());
    for (std::size_t age = 0; age < nodeCount_ && count < candidates.size(); age += stride) {
        if (const auto* node = nodeAtAge(age); node != nullptr && node->anchor >= oldest)
            candidates[count++] = node;
    }
    if (count == 0) return std::nullopt;

    const auto targetAge = depth * static_cast<float>(count - 1);
    std::size_t chosen = static_cast<std::size_t>(std::lround(targetAge));
    if (temper > 0.001F) {
        const auto random = keyedUnitFloat(
            {requested.seed, 0, static_cast<std::uint64_t>(tape_.newestIndex()), 0, 1});
        const auto randomIndex = static_cast<std::size_t>(random * static_cast<float>(count));
        const auto blend = static_cast<float>(chosen) * (1.0F - temper) +
                           static_cast<float>(std::min(randomIndex, count - 1)) * temper;
        chosen = std::min(static_cast<std::size_t>(std::lround(blend)), count - 1);
    }
    return MemorySelection{candidates[chosen]->id, candidates[chosen]->anchor};
}

std::optional<MemorySelection> LivingMemory::query(const MemoryQuery& requested,
                                                   std::int64_t now) const noexcept {
    if (hold_ && held_.has_value()) return held_;
    return select(requested, now);
}

void LivingMemory::setHold(bool held, const MemoryQuery& query, std::int64_t now) noexcept {
    if (held && !hold_) {
        held_ = select(query, now);
        captureHeldAudio();
    }
    if (!held) {
        held_.reset();
        pinLength_ = 0;
    }
    hold_ = held;
}

void LivingMemory::captureHeldAudio() noexcept {
    pinLength_ = 0;
    if (!held_.has_value() || pinLeft_.empty()) return;
    pinStart_ = std::max(held_->anchor, tape_.oldestIndex());
    const auto available = tape_.newestIndex() - pinStart_ + 1;
    if (available <= 0) return;
    pinLength_ = std::min(pinLeft_.size(), static_cast<std::size_t>(available));
    for (std::size_t index = 0; index < pinLength_; ++index) {
        const auto frame = tape_.readAbsolute(pinStart_ + static_cast<std::int64_t>(index));
        if (!frame.has_value()) {
            pinLength_ = index;
            break;
        }
        pinLeft_[index] = frame->left;
        pinRight_[index] = frame->right;
    }
}

AudioFrame LivingMemory::readPin(double position) const noexcept {
    if (pinLength_ == 0) return {};
    const auto length = static_cast<double>(pinLength_);
    position = std::fmod(position, length);
    if (position < 0.0) position += length;
    const auto lower = static_cast<std::size_t>(std::floor(position));
    const auto upper = (lower + 1) % pinLength_;
    const auto fraction = static_cast<float>(position - static_cast<double>(lower));
    return {pinLeft_[lower] + fraction * (pinLeft_[upper] - pinLeft_[lower]),
            pinRight_[lower] + fraction * (pinRight_[upper] - pinRight_[lower])};
}

AudioFrame LivingMemory::readDelay(float delaySamples) const noexcept {
    if (!hold_ || pinLength_ < 2) return tape_.readDelay(delaySamples);
    constexpr std::size_t maximumCrossfade = 64;
    const auto crossfade = std::min(maximumCrossfade, pinLength_ / 4);
    const auto loopLength = pinLength_ - crossfade;
    if (loopLength < 2) return readPin(0.0);

    const auto delay = static_cast<double>(std::max(0.0F, sanitizeFinite(delaySamples)));
    const auto requested = static_cast<double>(tape_.newestIndex()) - delay;
    auto position =
        std::fmod(requested - static_cast<double>(pinStart_), static_cast<double>(loopLength));
    if (position < 0.0) position += static_cast<double>(loopLength);
    const auto head = readPin(position);
    if (crossfade == 0 || position >= static_cast<double>(crossfade)) return head;
    const auto tail = readPin(position + static_cast<double>(loopLength));
    const auto phase = static_cast<float>(position / static_cast<double>(crossfade));
    return {tail.left + phase * (head.left - tail.left),
            tail.right + phase * (head.right - tail.right)};
}

} // namespace echotroph
