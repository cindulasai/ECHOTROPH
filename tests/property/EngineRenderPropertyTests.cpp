#include "engine/EchotrophEngine.h"

#include <array>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <limits>
#include <vector>

using Catch::Approx;

namespace {

struct Render final {
    std::vector<float> left;
    std::vector<float> right;
};

Render render(const std::vector<float>& input, const std::vector<std::size_t>& blocks,
              echotroph::OrganismId organism = echotroph::OrganismId::weave) {
    echotroph::EchotrophEngine engine;
    REQUIRE(engine.prepare({.sampleRate = 8'000.0,
                            .maximumBlockSize = 257,
                            .inputChannels = 1,
                            .outputChannels = 2,
                            .memorySeconds = 2.0}));
    engine.setParameter(echotroph::ParameterId::organism, static_cast<float>(organism) / 4.0F);
    engine.setParameter(echotroph::ParameterId::mix, 0.85F);
    engine.setParameter(echotroph::ParameterId::activity, 0.7F);

    Render result{std::vector<float>(input.size()), std::vector<float>(input.size())};
    std::size_t position = 0;
    std::size_t blockIndex = 0;
    while (position < input.size()) {
        const auto requested = blocks[blockIndex++ % blocks.size()];
        const auto count = std::min(requested, input.size() - position);
        engine.process(input.data() + position, nullptr, result.left.data() + position,
                       result.right.data() + position, count);
        position += count;
    }
    return result;
}

} // namespace

TEST_CASE("engine output is invariant to host block partition", "[engine][property][partition]") {
    std::vector<float> input(12'000);
    for (std::size_t i = 0; i < input.size(); ++i)
        input[i] = static_cast<float>(0.2 * std::sin(static_cast<double>(i) * 0.071));

    const auto single = render(input, {1});
    const auto fixed = render(input, {256});
    const auto irregular = render(input, {3, 97, 1, 251, 16, 43});
    for (std::size_t i = 0; i < input.size(); ++i) {
        REQUIRE(fixed.left[i] == Approx(single.left[i]).margin(1.0e-6F));
        REQUIRE(irregular.left[i] == Approx(single.left[i]).margin(1.0e-6F));
        REQUIRE(fixed.right[i] == Approx(single.right[i]).margin(1.0e-6F));
        REQUIRE(irregular.right[i] == Approx(single.right[i]).margin(1.0e-6F));
    }
}

TEST_CASE("future input cannot influence earlier output", "[engine][property][causality]") {
    std::vector<float> first(4'000, 0.1F);
    auto second = first;
    for (std::size_t i = 2'000; i < second.size(); ++i)
        second[i] = (i % 2 == 0) ? 0.9F : -0.9F;
    const auto a = render(first, {127});
    const auto b = render(second, {127});
    for (std::size_t i = 0; i < 2'000; ++i) {
        REQUIRE(a.left[i] == Approx(b.left[i]).margin(1.0e-7F));
        REQUIRE(a.right[i] == Approx(b.right[i]).margin(1.0e-7F));
    }
}

TEST_CASE("engine normalizes non-finite input and every organism stays finite",
          "[engine][property][finite]") {
    std::vector<float> input(3'000, 0.2F);
    input[900] = std::numeric_limits<float>::quiet_NaN();
    input[1'100] = std::numeric_limits<float>::infinity();
    for (int organism = 0; organism < 5; ++organism) {
        const auto output =
            render(input, {17, 256, 1}, static_cast<echotroph::OrganismId>(organism));
        for (std::size_t i = 0; i < input.size(); ++i) {
            REQUIRE(std::isfinite(output.left[i]));
            REQUIRE(std::isfinite(output.right[i]));
            REQUIRE(std::abs(output.left[i]) <= 1.0F);
            REQUIRE(std::abs(output.right[i]) <= 1.0F);
        }
    }
}

TEST_CASE("continuous parameter steps are smoothed on the audio timeline", "[engine][automation]") {
    constexpr std::size_t blockSize = 1'024;
    echotroph::EchotrophEngine engine;
    REQUIRE(engine.prepare({.sampleRate = 48'000.0,
                            .maximumBlockSize = blockSize,
                            .inputChannels = 1,
                            .outputChannels = 2,
                            .memorySeconds = 1.0}));
    engine.setParameter(echotroph::ParameterId::bypass, 1.0F);

    std::array<float, blockSize> input{};
    std::array<float, blockSize> left{};
    std::array<float, blockSize> right{};
    for (std::size_t index = 0; index < input.size(); ++index)
        input[index] = index % 2 == 0 ? 0.1F : -0.1F;
    engine.process(input.data(), nullptr, left.data(), right.data(), blockSize);

    engine.setParameter(echotroph::ParameterId::outputTrim, 1.0F);
    engine.process(input.data(), nullptr, left.data(), right.data(), blockSize);

    REQUIRE(std::abs(left.front()) < 0.15F);
    REQUIRE(std::abs(left.back()) > std::abs(left.front()) * 2.0F);
}
