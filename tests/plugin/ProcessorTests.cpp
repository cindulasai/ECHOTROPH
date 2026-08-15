#include "plugin/PluginProcessor.h"

#include <array>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <cstddef>
#include <juce_audio_processors/juce_audio_processors.h>
#include <memory>
#include <vector>

TEST_CASE("processor publishes stable controls and supported layouts", "[plugin]") {
    echotroph::PluginProcessor processor;
    REQUIRE(processor.getParameters().size() == 16);
    REQUIRE(processor.getParameterTree().getParameter("memory") != nullptr);
    REQUIRE(processor.getParameterTree().getParameter("temper") != nullptr);
    REQUIRE(processor.getParameterTree().getParameter("mix") != nullptr);

    juce::AudioProcessor::BusesLayout monoToStereo;
    monoToStereo.inputBuses.add(juce::AudioChannelSet::mono());
    monoToStereo.outputBuses.add(juce::AudioChannelSet::stereo());
    REQUIRE(processor.isBusesLayoutSupported(monoToStereo));
    REQUIRE(processor.getTailLengthSeconds() >= 60.0);
}

TEST_CASE("processor transforms audio and remains finite", "[plugin]") {
    echotroph::PluginProcessor processor;
    processor.setPlayConfigDetails(1, 2, 48'000.0, 512);
    processor.prepareToPlay(48'000.0, 512);
    juce::AudioBuffer<float> buffer(2, 4'096);
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        const auto value = static_cast<float>(0.2 * std::sin(static_cast<double>(i) * 0.043));
        buffer.setSample(0, i, value);
        buffer.setSample(1, i, 0.0F);
    }
    juce::MidiBuffer midi;
    processor.processBlock(buffer, midi);
    double energy = 0.0;
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            const auto value = buffer.getSample(channel, i);
            REQUIRE(std::isfinite(value));
            energy += static_cast<double>(value * value);
        }
    REQUIRE(energy > 1.0e-4);
}

TEST_CASE("processor state restores published parameters", "[plugin][state]") {
    echotroph::PluginProcessor source;
    static constexpr std::array parameterIds{
        "organism", "memory",         "temper",     "activity",      "form",           "time",
        "regen",    "space",          "mix",        "input_trim_db", "output_trim_db", "hold",
        "sync",     "pitch_relation", "trail_mode", "bypass",
    };
    for (std::size_t index = 0; index < parameterIds.size(); ++index) {
        auto* parameter = source.getParameterTree().getParameter(parameterIds[index]);
        REQUIRE(parameter != nullptr);
        auto value = static_cast<float>(index + 1) / static_cast<float>(parameterIds.size() + 1);
        if (index == 0) value = 0.5F;
        if (index == 11 || index == 12 || index == 15) value = index == 12 ? 1.0F : 0.0F;
        if (index == 13) value = 2.0F / 3.0F;
        if (index == 14) value = 1.0F;
        parameter->setValueNotifyingHost(value);
    }
    auto* mix = source.getParameterTree().getParameter("mix");
    REQUIRE(mix != nullptr);
    mix->setValueNotifyingHost(0.81F);
    juce::MemoryBlock state;
    source.getStateInformation(state);

    echotroph::PluginProcessor restored;
    restored.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    const auto* restoredMix = restored.getParameterTree().getRawParameterValue("mix");
    REQUIRE(restoredMix != nullptr);
    REQUIRE(std::abs(restoredMix->load() - 0.81F) < 0.001F);
    for (const auto* id : parameterIds) {
        INFO("parameter " << id);
        const auto* sourceParameter = source.getParameterTree().getParameter(id);
        const auto* restoredParameter = restored.getParameterTree().getParameter(id);
        REQUIRE(sourceParameter != nullptr);
        REQUIRE(restoredParameter != nullptr);
        REQUIRE(restoredParameter->getValue() ==
                Catch::Approx(sourceParameter->getValue()).margin(1.0e-6F));
    }
}

TEST_CASE("processor state rejects malformed future and oversized payloads", "[plugin][state]") {
    echotroph::PluginProcessor processor;
    auto* mix = processor.getParameterTree().getParameter("mix");
    REQUIRE(mix != nullptr);
    mix->setValueNotifyingHost(0.23F);

    const std::array malformed{std::byte{0x45}, std::byte{0x43}, std::byte{0x48}};
    processor.setStateInformation(malformed.data(), static_cast<int>(malformed.size()));
    REQUIRE(processor.getParameterTree().getRawParameterValue("mix")->load() ==
            Catch::Approx(0.23F));

    auto future = processor.getParameterTree().copyState();
    future.setProperty("schema", echotroph::PluginProcessor::currentStateSchema + 1, nullptr);
    const auto futureXml = future.createXml();
    REQUIRE(futureXml != nullptr);
    juce::MemoryBlock futureBytes;
    juce::AudioProcessor::copyXmlToBinary(*futureXml, futureBytes);
    processor.setStateInformation(futureBytes.getData(), static_cast<int>(futureBytes.getSize()));
    REQUIRE(processor.getParameterTree().getRawParameterValue("mix")->load() ==
            Catch::Approx(0.23F));

    std::vector<std::byte> oversized(echotroph::PluginProcessor::maximumStateBytes + 1);
    processor.setStateInformation(oversized.data(), static_cast<int>(oversized.size()));
    REQUIRE(processor.getParameterTree().getRawParameterValue("mix")->load() ==
            Catch::Approx(0.23F));
}
