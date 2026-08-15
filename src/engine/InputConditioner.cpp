#include "engine/InputConditioner.h"

#include "core/Finite.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

void InputConditioner::prepare(double sampleRate) noexcept {
    leftDc_.prepare(sampleRate, 8.0);
    rightDc_.prepare(sampleRate, 8.0);
    gain_ = 1.0F;
    invalidSamples_ = 0;
}

void InputConditioner::reset() noexcept {
    leftDc_.reset();
    rightDc_.reset();
    invalidSamples_ = 0;
}

void InputConditioner::setTrimNormalized(float normalized) noexcept {
    normalized = std::clamp(sanitizeFinite(normalized), 0.0F, 1.0F);
    const auto decibels =
        normalized <= 0.5F ? -24.0F + normalized * 48.0F : (normalized - 0.5F) * 36.0F;
    gain_ = std::pow(10.0F, decibels / 20.0F);
}

AudioFrame InputConditioner::process(AudioFrame input) noexcept {
    if (!std::isfinite(input.left)) {
        input.left = 0.0F;
        ++invalidSamples_;
    }
    if (!std::isfinite(input.right)) {
        input.right = 0.0F;
        ++invalidSamples_;
    }
    return {leftDc_.process(input.left * gain_), rightDc_.process(input.right * gain_)};
}

} // namespace echotroph
