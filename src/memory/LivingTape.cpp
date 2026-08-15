#include "memory/LivingTape.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

bool LivingTape::prepare(std::size_t capacity) {
    if (capacity < 2) return false;
    left_.assign(capacity, 0.0F);
    right_.assign(capacity, 0.0F);
    write_ = size_ = 0;
    newest_ = -1;
    return true;
}

void LivingTape::reset() noexcept {
    std::fill(left_.begin(), left_.end(), 0.0F);
    std::fill(right_.begin(), right_.end(), 0.0F);
    write_ = size_ = 0;
    newest_ = -1;
}

void LivingTape::push(AudioFrame frame) noexcept {
    if (left_.empty()) return;
    frame = sanitized(frame);
    left_[write_] = frame.left;
    right_[write_] = frame.right;
    write_ = (write_ + 1) % left_.size();
    size_ = std::min(size_ + 1, left_.size());
    ++newest_;
}

AudioFrame LivingTape::readIntegerDelay(std::size_t delay) const noexcept {
    if (size_ == 0) return {};
    delay = std::min(delay, size_ - 1);
    const auto newestSlot = (write_ + left_.size() - 1) % left_.size();
    const auto slot = (newestSlot + left_.size() - (delay % left_.size())) % left_.size();
    return {left_[slot], right_[slot]};
}

AudioFrame LivingTape::readDelay(float delaySamples) const noexcept {
    if (size_ == 0) return {};
    const auto delay =
        std::clamp(sanitizeFinite(delaySamples), 0.0F, static_cast<float>(size_ - 1));
    const auto lower = static_cast<std::size_t>(std::floor(delay));
    const auto fraction = delay - static_cast<float>(lower);
    const auto a = readIntegerDelay(lower);
    const auto b = readIntegerDelay(std::min(lower + 1, size_ - 1));
    return {a.left + fraction * (b.left - a.left), a.right + fraction * (b.right - a.right)};
}

std::optional<AudioFrame> LivingTape::readAbsolute(std::int64_t index) const noexcept {
    if (index < oldestIndex() || index > newest_) return std::nullopt;
    return readIntegerDelay(static_cast<std::size_t>(newest_ - index));
}

std::int64_t LivingTape::oldestIndex() const noexcept {
    return size_ == 0 ? 0 : newest_ - static_cast<std::int64_t>(size_) + 1;
}

} // namespace echotroph
