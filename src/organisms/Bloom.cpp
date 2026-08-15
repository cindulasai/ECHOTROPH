#include "organisms/Bloom.h"

#include <algorithm>
#include <cmath>

namespace echotroph {
namespace {
void hadamard(std::array<float, 16>& values) noexcept {
    for (std::size_t stride = 1; stride < values.size(); stride *= 2)
        for (std::size_t base = 0; base < values.size(); base += stride * 2)
            for (std::size_t i = 0; i < stride; ++i) {
                const auto a = values[base + i];
                const auto b = values[base + i + stride];
                values[base + i] = a + b;
                values[base + i + stride] = a - b;
            }
    for (auto& value : values)
        value *= 0.25F;
}
} // namespace

bool Bloom::prepare(double sampleRate, std::size_t maximumDelay) {
    sampleRate_ = sampleRate;
    static constexpr std::array primes{149, 211, 263, 331, 397, 457, 523,  587,
                                       653, 719, 787, 857, 929, 997, 1069, 1151};
    const auto scale = static_cast<float>(sampleRate / 8'000.0);
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        if (!lines_[i].prepare(maximumDelay)) return false;
        delays_[i] =
            std::min(static_cast<float>(maximumDelay - 1), static_cast<float>(primes[i]) * scale);
        damping_[i].prepare(sampleRate, 2'200.0 + static_cast<double>(i) * 130.0);
    }
    reset();
    return true;
}

void Bloom::reset() noexcept {
    for (auto& line : lines_)
        line.reset();
    for (auto& filter : damping_)
        filter.reset();
    state_.fill(0.0F);
    mixed_.fill(0.0F);
}

AudioFrame Bloom::process(AudioFrame live, const OrganismContext& c) noexcept {
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        const auto sizeScale =
            (0.55F + c.parameters.time * 1.15F) * (0.82F + c.parameters.form * 0.28F);
        const auto modulation = std::sin(static_cast<double>(c.sample) *
                                         (0.00003 + 0.000004 * static_cast<double>(i))) *
                                c.parameters.temper * 2.5F;
        state_[i] =
            lines_[i].read(std::max(1.0F, delays_[i] * sizeScale + static_cast<float>(modulation)));
        mixed_[i] = state_[i];
    }
    hadamard(mixed_);
    const auto feedback = 0.68F + c.parameters.regen * 0.29F;
    const auto memoryDelay =
        1.0F + c.parameters.memory * c.parameters.memory *
                   static_cast<float>(std::max<std::size_t>(2, c.memory.tape().size()) - 2);
    const auto remembered = c.memory.readDelay(memoryDelay);
    const auto liveMono = 0.5F * (live.left + live.right);
    const auto memoryMono = 0.5F * (remembered.left + remembered.right);
    const auto input = liveMono * (0.92F - c.parameters.memory * 0.52F) +
                       memoryMono * (0.08F + c.parameters.memory * 0.52F);
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        const auto voice =
            std::clamp(c.parameters.activity * 16.0F + 1.0F - static_cast<float>(i), 0.0F, 1.0F);
        const auto injectionShape = i % 3 == 0 ? 0.17F : (i % 3 == 1 ? -0.11F : 0.07F);
        const auto injected = input * injectionShape * (0.22F + voice * 0.78F);
        const auto diffusion =
            state_[i] * (1.0F - c.parameters.form) + mixed_[i] * c.parameters.form;
        lines_[i].push(injected + damping_[i].process(diffusion) * feedback);
    }
    AudioFrame output{live.left * 0.03F, live.right * 0.03F};
    for (std::size_t i = 0; i < state_.size(); ++i) {
        const auto voice =
            std::clamp(c.parameters.activity * 16.0F + 1.0F - static_cast<float>(i), 0.0F, 1.0F);
        output.left += state_[i] * (i % 2 == 0 ? 0.08F : -0.035F) * (0.2F + voice * 0.8F);
        output.right += state_[i] * (i % 2 == 1 ? 0.08F : 0.035F) * (0.2F + voice * 0.8F);
    }
    return output;
}

std::size_t Bloom::allocatedDelayBytes() const noexcept {
    std::size_t samples = 0;
    for (const auto& line : lines_)
        samples += line.capacity();
    return samples * sizeof(float);
}

} // namespace echotroph
