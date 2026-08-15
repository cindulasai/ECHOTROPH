#include "engine/StereoSafety.h"

#include "core/Finite.h"
#include "core/Windows.h"

#include <algorithm>
#include <cmath>

namespace echotroph {

void StereoSafety::prepare(double sampleRate) noexcept {
    sampleRate = std::max(1.0, sanitizeFinite(sampleRate, 48'000.0));
    releaseCoefficient_ = static_cast<float>(std::exp(-1.0 / (0.2 * sampleRate)));
    reset();
}

void StereoSafety::reset() noexcept {
    safetyGain_ = 1.0F;
    bypassMix_ = 0.0F;
    gainReductionDb_ = 0.0F;
    firstSample_ = true;
}

AudioFrame StereoSafety::process(AudioFrame dry, AudioFrame wet, float space, float mix,
                                 float outputTrim, bool bypass) noexcept {
    dry = sanitized(dry);
    wet = sanitized(wet);
    space = std::clamp(sanitizeFinite(space), 0.0F, 1.0F);
    mix = std::clamp(sanitizeFinite(mix), 0.0F, 1.0F);

    const auto mid = 0.5F * (wet.left + wet.right);
    const auto side = 0.5F * (wet.left - wet.right) * (0.5F + 1.5F * space);
    wet = {mid + side, mid - side};

    const auto mixGains = equalPower(mix);
    AudioFrame combined{dry.left * mixGains.first + wet.left * mixGains.second,
                        dry.right * mixGains.first + wet.right * mixGains.second};

    const auto bypassTarget = bypass ? 1.0F : 0.0F;
    if (firstSample_) {
        bypassMix_ = bypassTarget;
        firstSample_ = false;
    } else {
        bypassMix_ += (bypassTarget - bypassMix_) * 0.02F;
    }
    const auto bypassGains = equalPower(bypassMix_);
    combined = {combined.left * bypassGains.first + dry.left * bypassGains.second,
                combined.right * bypassGains.first + dry.right * bypassGains.second};

    outputTrim = std::clamp(sanitizeFinite(outputTrim), 0.0F, 1.0F);
    const auto outputDb = -24.0F + outputTrim * 36.0F;
    const auto outputGain = std::pow(10.0F, outputDb / 20.0F);
    combined.left *= outputGain;
    combined.right *= outputGain;

    constexpr auto ceiling = 0.89125094F;
    const auto peak = std::max(std::abs(combined.left), std::abs(combined.right));
    const auto targetGain = peak > ceiling ? ceiling / peak : 1.0F;
    if (targetGain < safetyGain_)
        safetyGain_ = targetGain;
    else
        safetyGain_ = targetGain + releaseCoefficient_ * (safetyGain_ - targetGain);

    combined.left = std::clamp(sanitizeFinite(combined.left * safetyGain_), -1.0F, 1.0F);
    combined.right = std::clamp(sanitizeFinite(combined.right * safetyGain_), -1.0F, 1.0F);
    gainReductionDb_ =
        safetyGain_ < 1.0F ? -20.0F * std::log10(std::max(safetyGain_, 1.0e-9F)) : 0.0F;
    return combined;
}

} // namespace echotroph
