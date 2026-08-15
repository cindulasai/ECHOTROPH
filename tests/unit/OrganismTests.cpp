#include "engine/EchotrophEngine.h"
#include "engine/Parameters.h"
#include "memory/LivingMemory.h"
#include "organisms/OrganismRack.h"

#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <vector>

namespace {

std::vector<float> renderMacro(echotroph::OrganismId organism, echotroph::ParameterId macro,
                               float value) {
    constexpr auto sampleRate = 8'000.0;
    constexpr std::size_t sampleCount = 20'000;
    echotroph::EchotrophEngine engine;
    REQUIRE(engine.prepare({.sampleRate = sampleRate,
                            .maximumBlockSize = 127,
                            .inputChannels = 1,
                            .outputChannels = 2,
                            .memorySeconds = 2.0}));
    engine.setParameter(echotroph::ParameterId::organism, static_cast<float>(organism) / 4.0F);
    engine.setParameter(echotroph::ParameterId::activity, 0.62F);
    engine.setParameter(echotroph::ParameterId::form, 0.48F);
    engine.setParameter(echotroph::ParameterId::time, 0.46F);
    engine.setParameter(echotroph::ParameterId::regen, 0.52F);
    engine.setParameter(echotroph::ParameterId::space, 0.68F);
    engine.setParameter(echotroph::ParameterId::mix, 0.78F);
    engine.setParameter(macro, value);

    std::vector<float> input(sampleCount);
    std::vector<float> output(sampleCount);
    std::vector<float> right(sampleCount);
    constexpr auto pi = 3.14159265358979323846;
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        const auto seconds = static_cast<double>(sample) / sampleRate;
        const auto section = static_cast<float>((sample / 1'000) % 5) / 5.0F;
        input[sample] = static_cast<float>(
            (0.08 + 0.24 * section) *
            (std::sin(2.0 * pi * 83.0 * seconds) + 0.37 * std::sin(2.0 * pi * 131.7 * seconds)));
    }
    for (std::size_t position = 0; position < sampleCount; position += 127) {
        const auto count = std::min<std::size_t>(127, sampleCount - position);
        engine.process(input.data() + position, nullptr, output.data() + position,
                       right.data() + position, count);
    }
    for (std::size_t sample = 0; sample < sampleCount; ++sample)
        output[sample] = 0.71F * output[sample] + 0.29F * right[sample];
    return output;
}

} // namespace

TEST_CASE("all five organisms produce finite distinct sustained textures", "[organisms][lyra]") {
    constexpr auto sampleRate = 8'000.0;
    std::array<double, 5> signatures{};

    for (int organism = 0; organism < 5; ++organism) {
        echotroph::LivingMemory memory;
        REQUIRE(memory.prepare(sampleRate, 16'000));
        echotroph::OrganismRack rack;
        REQUIRE(rack.prepare(sampleRate, 16'000));
        auto parameters = echotroph::defaultParameters();
        parameters.organism = static_cast<echotroph::OrganismId>(organism);
        parameters.activity = 0.72F;
        parameters.temper = 0.48F;
        parameters.time = 0.38F;
        parameters.regen = 0.4F;
        parameters.space = 0.8F;

        double energy = 0.0;
        double weighted = 0.0;
        for (std::int64_t sample = 0; sample < 12'000; ++sample) {
            constexpr auto pi = 3.14159265358979323846;
            const auto phase = static_cast<double>(sample) / sampleRate;
            const auto source = static_cast<float>(0.25 * std::sin(2.0 * pi * 83.0 * phase) +
                                                   0.12 * std::sin(2.0 * pi * 127.3 * phase));
            const echotroph::AudioFrame input{source, source};
            memory.push(input, sample);
            const auto output = rack.process(input, memory, parameters, sample, 91);
            REQUIRE(std::isfinite(output.left));
            REQUIRE(std::isfinite(output.right));
            if (sample > 4'000) {
                energy +=
                    static_cast<double>(output.left * output.left + output.right * output.right);
                weighted +=
                    static_cast<double>(output.left) * static_cast<double>((sample % 97) + 1);
            }
        }
        REQUIRE(energy > 1.0e-3);
        signatures[static_cast<std::size_t>(organism)] = weighted / std::sqrt(energy);
    }

    for (std::size_t a = 0; a < signatures.size(); ++a)
        for (std::size_t b = a + 1; b < signatures.size(); ++b)
            REQUIRE(std::abs(signatures[a] - signatures[b]) > 1.0e-4);
}

TEST_CASE("organism changes remain bounded", "[organisms][transition]") {
    echotroph::LivingMemory memory;
    REQUIRE(memory.prepare(8'000.0, 16'000));
    echotroph::OrganismRack rack;
    REQUIRE(rack.prepare(8'000.0, 16'000));
    auto parameters = echotroph::defaultParameters();

    float previous = 0.0F;
    for (std::int64_t sample = 0; sample < 8'000; ++sample) {
        parameters.organism = static_cast<echotroph::OrganismId>((sample / 400) % 5);
        const echotroph::AudioFrame input{0.2F, 0.2F};
        memory.push(input, sample);
        const auto output = rack.process(input, memory, parameters, sample, 7);
        REQUIRE(std::isfinite(output.left));
        REQUIRE(std::abs(output.left) < 2.0F);
        REQUIRE(std::abs(output.left - previous) < 1.0F);
        previous = output.left;
    }
}

TEST_CASE("complete engine audio storage stays inside the declared memory budget",
          "[engine][memory]") {
    echotroph::EchotrophEngine engine;
    REQUIRE(engine.prepare({.sampleRate = 192'000.0,
                            .maximumBlockSize = 2'048,
                            .inputChannels = 2,
                            .outputChannels = 2,
                            .memorySeconds = 32.0}));
    REQUIRE(engine.allocatedAudioBytes() < 64ULL * 1024ULL * 1024ULL);
}

TEST_CASE("every primary macro changes every organism audibly", "[organisms][macros]") {
    static constexpr std::array macros{
        echotroph::ParameterId::memory,   echotroph::ParameterId::temper,
        echotroph::ParameterId::activity, echotroph::ParameterId::form,
        echotroph::ParameterId::time,     echotroph::ParameterId::regen,
        echotroph::ParameterId::space,    echotroph::ParameterId::mix,
    };
    for (int organismIndex = 0; organismIndex < 5; ++organismIndex) {
        const auto organism = static_cast<echotroph::OrganismId>(organismIndex);
        for (const auto macro : macros) {
            DYNAMIC_SECTION("organism " << organismIndex << " macro " << static_cast<int>(macro)) {
                const auto low = renderMacro(organism, macro, 0.15F);
                const auto high = renderMacro(organism, macro, 0.85F);
                double difference = 0.0;
                for (std::size_t sample = 8'000; sample < low.size(); ++sample)
                    difference += std::abs(static_cast<double>(low[sample] - high[sample]));
                difference /= static_cast<double>(low.size() - 8'000);
                REQUIRE(difference > 1.0e-6);
            }
        }
    }
}
