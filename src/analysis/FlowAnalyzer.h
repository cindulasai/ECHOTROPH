#pragma once

#include <cstdint>

namespace echotroph {

struct FlowResult final {
    float level{};
    float change{};
    float salience{};
    bool valid{};
    bool opportunity{};
};

class FlowAnalyzer final {
  public:
    void prepare(double sampleRate, std::int64_t refractorySamples,
                 std::int64_t continuitySamples) noexcept;
    void reset() noexcept;
    [[nodiscard]] FlowResult process(float monoSample, std::int64_t sampleIndex) noexcept;

  private:
    float fast_{};
    float slow_{};
    float baseline_{};
    float previous_{};
    float fastCoefficient_{0.1F};
    float slowCoefficient_{0.01F};
    float baselineCoefficient_{0.001F};
    std::int64_t refractory_{1};
    std::int64_t continuity_{1};
    std::int64_t lastOpportunity_{};
    bool transientArmed_{true};
};

} // namespace echotroph
