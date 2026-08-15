#include "plugin/PluginProcessor.h"

#include "ui/PluginEditor.h"

#include <algorithm>
#include <array>
#include <juce_audio_utils/juce_audio_utils.h>

namespace echotroph {
namespace {

constexpr std::array organismNames{"Weave", "Murmur", "Graft", "Tide", "Bloom"};
constexpr std::array pitchNames{"Follow", "Ratio", "Scale", "Free"};
constexpr std::array trailNames{"Trails", "Cut"};

[[nodiscard]] juce::StringArray strings(auto const& values) {
    juce::StringArray result;
    for (const auto* value : values)
        result.add(value);
    return result;
}

} // namespace

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters_(*this, nullptr, "ECHOTROPH_STATE", createParameterLayout()) {
}

juce::AudioProcessorValueTreeState::ParameterLayout PluginProcessor::createParameterLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    const auto addFloat = [&layout](const char* id, const char* name, float defaultValue) {
        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{id, 1}, name, juce::NormalisableRange<float>{0.0F, 1.0F, 0.0001F},
            defaultValue));
    };
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"organism", 1},
                                                            "Organism", strings(organismNames), 0));
    addFloat("memory", "Memory", 0.35F);
    addFloat("temper", "Temper", 0.28F);
    addFloat("activity", "Activity", 0.42F);
    addFloat("form", "Form", 0.50F);
    addFloat("time", "Time", 0.44F);
    addFloat("regen", "Regen", 0.30F);
    addFloat("space", "Space", 0.55F);
    addFloat("mix", "Mix", 0.50F);
    addFloat("input_trim_db", "Input", 0.50F);
    addFloat("output_trim_db", "Output", 2.0F / 3.0F);
    layout.add(
        std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"hold", 1}, "Hold", false));
    layout.add(
        std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"sync", 1}, "Sync", false));
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"pitch_relation", 1},
                                                            "Pitch", strings(pitchNames), 0));
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"trail_mode", 1},
                                                            "Trails", strings(trailNames), 0));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"bypass", 1}, "Bypass",
                                                          false));
    return layout;
}

void PluginProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    preparedBlockSize_ = std::max(1, samplesPerBlock);
    monoScratch_.assign(static_cast<std::size_t>(preparedBlockSize_), 0.0F);
    const auto inputChannels = static_cast<std::uint32_t>(std::max(1, getTotalNumInputChannels()));
    const auto outputChannels =
        static_cast<std::uint32_t>(std::max(1, getTotalNumOutputChannels()));
    if (!engine_.prepare({sampleRate, static_cast<std::uint32_t>(preparedBlockSize_), inputChannels,
                          outputChannels, 32.0})) {
        const auto fallbackPrepared = engine_.prepare({48'000.0, 512, 2, 2, 8.0});
        jassert(fallbackPrepared);
        juce::ignoreUnused(fallbackPrepared);
    }
}

void PluginProcessor::releaseResources() {
}

bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();
    const auto validInput =
        input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo();
    const auto validOutput =
        output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
    return validInput && validOutput;
}

void PluginProcessor::updateEngineParameters() noexcept {
    const auto load = [this](const char* id) {
        if (const auto* value = parameters_.getRawParameterValue(id)) return value->load();
        return 0.0F;
    };
    engine_.setParameter(ParameterId::organism, load("organism") / 4.0F);
    engine_.setParameter(ParameterId::memory, load("memory"));
    engine_.setParameter(ParameterId::temper, load("temper"));
    engine_.setParameter(ParameterId::activity, load("activity"));
    engine_.setParameter(ParameterId::form, load("form"));
    engine_.setParameter(ParameterId::time, load("time"));
    engine_.setParameter(ParameterId::regen, load("regen"));
    engine_.setParameter(ParameterId::space, load("space"));
    engine_.setParameter(ParameterId::mix, load("mix"));
    engine_.setParameter(ParameterId::inputTrim, load("input_trim_db"));
    engine_.setParameter(ParameterId::outputTrim, load("output_trim_db"));
    engine_.setParameter(ParameterId::hold, load("hold"));
    engine_.setParameter(ParameterId::sync, load("sync"));
    engine_.setParameter(ParameterId::pitchRelation, load("pitch_relation") / 3.0F);
    engine_.setParameter(ParameterId::trailMode, load("trail_mode"));
    engine_.setParameter(ParameterId::bypass, load("bypass"));
}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    midi.clear();
    updateEngineParameters();
    const auto inputChannels = getTotalNumInputChannels();
    const auto outputChannels = getTotalNumOutputChannels();
    for (int channel = inputChannels; channel < outputChannels; ++channel)
        buffer.clear(channel, 0, buffer.getNumSamples());

    auto position = 0;
    while (position < buffer.getNumSamples()) {
        const auto count = std::min(preparedBlockSize_, buffer.getNumSamples() - position);
        const auto* inputLeft = buffer.getReadPointer(0, position);
        const float* inputRight = inputChannels > 1 ? buffer.getReadPointer(1, position) : nullptr;
        auto* outputLeft = buffer.getWritePointer(0, position);
        float* outputRight = nullptr;
        if (outputChannels > 1) {
            outputRight = buffer.getWritePointer(1, position);
        } else {
            outputRight = monoScratch_.data();
        }
        engine_.process(inputLeft, inputRight, outputLeft, outputRight,
                        static_cast<std::size_t>(count));
        if (outputChannels == 1)
            for (int i = 0; i < count; ++i)
                outputLeft[i] = 0.5F * (outputLeft[i] + outputRight[i]);
        position += count;
    }
    visibleMemoryNodes_.store(engine_.memoryNodeCount(), std::memory_order_relaxed);
    safetyReductionDb_.store(engine_.safetyGainReductionDb(), std::memory_order_relaxed);
}

juce::AudioProcessorEditor* PluginProcessor::createEditor() {
    return new PluginEditor(*this);
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destination) {
    auto state = parameters_.copyState();
    state.setProperty("schema", currentStateSchema, nullptr);
    if (const auto xml = state.createXml()) copyXmlToBinary(*xml, destination);
}

void PluginProcessor::setStateInformation(const void* data, int bytes) {
    if (data == nullptr || bytes <= 0 || static_cast<std::size_t>(bytes) > maximumStateBytes)
        return;
    const auto xml = getXmlFromBinary(data, bytes);
    if (xml == nullptr) return;
    auto state = juce::ValueTree::fromXml(*xml);
    if (!state.isValid() || !state.hasType(parameters_.state.getType())) return;
    const auto schema = static_cast<int>(state.getProperty("schema", 0));
    if (schema < 0 || schema > currentStateSchema) return;
    parameters_.replaceState(state);
}

} // namespace echotroph

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new echotroph::PluginProcessor();
}
