#pragma once

#include "plugin/PluginProcessor.h"

#include <array>
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>

namespace echotroph {

class MemoryField final : public juce::Component {
  public:
    explicit MemoryField(PluginProcessor& processor);
    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    bool keyPressed(const juce::KeyPress&) override;

  private:
    void updateFromPoint(juce::Point<float> point);
    PluginProcessor& processor_;
    bool gestureActive_{};
};

class PluginEditor final : public juce::AudioProcessorEditor, private juce::Timer {
  public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

  private:
    void timerCallback() override;
    void styleSlider(juce::Slider&, juce::Label&, const juce::String&);

    PluginProcessor& processor_;
    MemoryField memoryField_;
    juce::Label title_;
    juce::Label subtitle_;
    juce::ComboBox organism_;
    juce::Label organismLabel_;
    std::array<juce::Slider, 8> macros_;
    std::array<juce::Label, 8> macroLabels_;
    juce::ToggleButton hold_{"HOLD"};
    juce::ToggleButton bypass_{"BYPASS"};
    juce::Label status_;
    juce::Label safety_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> organismAttachment_;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 8>
        macroAttachments_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> holdAttachment_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

} // namespace echotroph
