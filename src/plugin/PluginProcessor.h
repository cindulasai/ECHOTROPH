#pragma once

#include "engine/EchotrophEngine.h"

#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>

namespace echotroph {

class PluginProcessor final : public juce::AudioProcessor {
  public:
    PluginProcessor();
    ~PluginProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    [[nodiscard]] bool isBusesLayoutSupported(const BusesLayout&) const override;

    [[nodiscard]] juce::AudioProcessorEditor* createEditor() override;
    [[nodiscard]] bool hasEditor() const override { return true; }
    [[nodiscard]] const juce::String getName() const override { return JucePlugin_Name; }
    [[nodiscard]] bool acceptsMidi() const override { return false; }
    [[nodiscard]] bool producesMidi() const override { return false; }
    [[nodiscard]] bool isMidiEffect() const override { return false; }
    [[nodiscard]] double getTailLengthSeconds() const override { return 75.0; }
    [[nodiscard]] int getNumPrograms() override { return 1; }
    [[nodiscard]] int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    [[nodiscard]] const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    [[nodiscard]] juce::AudioProcessorValueTreeState& getParameterTree() noexcept {
        return parameters_;
    }
    [[nodiscard]] const juce::AudioProcessorValueTreeState& getParameterTree() const noexcept {
        return parameters_;
    }
    [[nodiscard]] std::size_t visibleMemoryNodes() const noexcept {
        return visibleMemoryNodes_.load();
    }
    [[nodiscard]] float safetyReductionDb() const noexcept { return safetyReductionDb_.load(); }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    static constexpr int currentStateSchema = 1;
    static constexpr std::size_t maximumStateBytes = 1024U * 1024U;

  private:
    void updateEngineParameters() noexcept;

    EchotrophEngine engine_;
    juce::AudioProcessorValueTreeState parameters_;
    std::vector<float> monoScratch_;
    std::atomic<std::size_t> visibleMemoryNodes_{};
    std::atomic<float> safetyReductionDb_{};
    int preparedBlockSize_{512};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};

} // namespace echotroph
