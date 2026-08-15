#include "analysis/FlowAnalyzer.h"

#include "core/Finite.h"

#include <algorithm>
#include <cmath>

namespace echotroph {
namespace {
[[nodiscard]] float coefficient(double milliseconds, double sampleRate) noexcept {
    return static_cast<float>(1.0 - std::exp(-1.0 / (milliseconds * 0.001 * sampleRate)));
}
} // namespace

void FlowAnalyzer::prepare(double sampleRate, std::int64_t refractorySamples,
                           std::int64_t continuitySamples) noexcept {
    sampleRate = std::max(1.0, sanitizeFinite(sampleRate, 48'000.0));
    fastCoefficient_ = coefficient(3.0, sampleRate);
    slowCoefficient_ = coefficient(80.0, sampleRate);
    baselineCoefficient_ = coefficient(1'000.0, sampleRate);
    refractory_ = std::max<std::int64_t>(1, refractorySamples);
    continuity_ = std::max<std::int64_t>(refractory_, continuitySamples);
    reset();
}

void FlowAnalyzer::reset() noexcept {
    fast_ = slow_ = baseline_ = previous_ = 0.0F;
    lastOpportunity_ = -continuity_;
    transientArmed_ = true;
}

FlowResult FlowAnalyzer::process(float sample, std::int64_t sampleIndex) noexcept {
    sample = sanitizeFinite(sample);
    const auto magnitude = std::abs(sample);
    fast_ += fastCoefficient_ * (magnitude - fast_);
    slow_ += slowCoefficient_ * (magnitude - slow_);
    baseline_ += baselineCoefficient_ * (magnitude - baseline_);
    const auto flux = std::max(0.0F, std::abs(sample - previous_) - 0.002F);
    previous_ = sample;

    const auto valid = slow_ > 1.0e-5F || magnitude > 1.0e-4F;
    const auto change = std::max(0.0F, fast_ - slow_) + flux;
    const auto salience = std::clamp(change * 4.0F + std::abs(slow_ - baseline_), 0.0F, 1.0F);
    const auto elapsed = sampleIndex - lastOpportunity_;
    if (change < 0.008F) transientArmed_ = true;
    const auto transient = valid && transientArmed_ && elapsed >= refractory_ && change > 0.02F;
    const auto continuity = valid && elapsed >= continuity_;
    const auto opportunity = transient || continuity;
    if (transient) transientArmed_ = false;
    if (opportunity) lastOpportunity_ = sampleIndex;
    return {slow_, change, salience, valid, opportunity};
}

} // namespace echotroph
