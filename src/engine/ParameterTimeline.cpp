#include "engine/ParameterTimeline.h"

#include "core/Finite.h"

#include <algorithm>

namespace echotroph {

bool ParameterTimeline::add(ParameterEvent event) noexcept {
    if (size_ == capacity) {
        overflowed_ = true;
        return false;
    }
    event.normalized = std::clamp(sanitizeFinite(event.normalized), 0.0F, 1.0F);
    events_[size_++] = event;
    return true;
}

void ParameterTimeline::prepareBlock(std::uint32_t blockSamples) noexcept {
    for (std::size_t i = 0; i < size_; ++i)
        events_[i].offset = std::min(events_[i].offset, blockSamples);

    const auto comesBefore = [](const ParameterEvent& a, const ParameterEvent& b) noexcept {
        if (a.offset != b.offset) return a.offset < b.offset;
        return static_cast<int>(a.id) < static_cast<int>(b.id);
    };
    // Stable insertion sort is intentionally used here. The timeline is fixed at 256 entries,
    // and unlike std::stable_sort this implementation cannot allocate on the audio thread.
    for (std::size_t input = 1; input < size_; ++input) {
        const auto event = events_[input];
        auto output = input;
        while (output > 0 && comesBefore(event, events_[output - 1])) {
            events_[output] = events_[output - 1];
            --output;
        }
        events_[output] = event;
    }

    std::size_t output = 0;
    for (std::size_t input = 0; input < size_; ++input) {
        if (output > 0 && events_[output - 1].offset == events_[input].offset &&
            events_[output - 1].id == events_[input].id) {
            events_[output - 1] = events_[input];
        } else {
            events_[output++] = events_[input];
        }
    }
    size_ = output;
    read_ = 0;
}

bool ParameterTimeline::popAt(std::uint32_t offset, ParameterEvent& event) noexcept {
    if (read_ >= size_ || events_[read_].offset != offset) return false;
    event = events_[read_++];
    return true;
}

void ParameterTimeline::clear() noexcept {
    size_ = 0;
    read_ = 0;
    overflowed_ = false;
}

} // namespace echotroph
