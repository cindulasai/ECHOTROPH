#include "ui/PluginEditor.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace echotroph {
namespace {
constexpr auto background = 0xff0b1012U;
constexpr auto panel = 0xff121b1dU;
constexpr auto panelLight = 0xff1b292bU;
constexpr auto ink = 0xffe6eee8U;
constexpr auto muted = 0xff8ca29dU;
constexpr auto moss = 0xff63d6afU;
constexpr auto coral = 0xffff826eU;
constexpr auto gold = 0xffe7c46aU;
constexpr std::array macroIds{"memory", "temper", "activity", "form",
                              "time",   "regen",  "space",    "mix"};
constexpr std::array macroNames{"MEMORY", "TEMPER", "ACTIVITY", "FORM",
                                "TIME",   "REGEN",  "SPACE",    "MIX"};
} // namespace

MemoryField::MemoryField(PluginProcessor& processor) : processor_(processor) {
    setName("Living Memory surface");
    setTitle("Memory selects recent to deep; Temper selects stable to feral");
    setWantsKeyboardFocus(true);
}

void MemoryField::paint(juce::Graphics& g) {
    const auto bounds = getLocalBounds().toFloat().reduced(1.0F);
    g.setColour(juce::Colour(panel));
    g.fillRoundedRectangle(bounds, 22.0F);
    g.setGradientFill({juce::Colour(moss).withAlpha(0.18F), bounds.getTopLeft(),
                       juce::Colour(coral).withAlpha(0.10F), bounds.getBottomRight(), false});
    g.fillRoundedRectangle(bounds.reduced(2.0F), 20.0F);

    g.setColour(juce::Colour(ink).withAlpha(0.08F));
    for (int i = 1; i < 4; ++i) {
        const auto x = bounds.getX() + bounds.getWidth() * static_cast<float>(i) / 4.0F;
        const auto y = bounds.getY() + bounds.getHeight() * static_cast<float>(i) / 4.0F;
        g.drawVerticalLine(static_cast<int>(x), bounds.getY() + 18.0F, bounds.getBottom() - 18.0F);
        g.drawHorizontalLine(static_cast<int>(y), bounds.getX() + 18.0F, bounds.getRight() - 18.0F);
    }

    const auto nodeCount = std::min(processor_.visibleMemoryNodes(), LivingMemory::maximumNodes);
    const auto captureMeter = juce::Rectangle<float>{bounds.getX() + 22.0F, bounds.getY() + 52.0F,
                                                     bounds.getWidth() - 44.0F, 8.0F};
    g.setColour(juce::Colour(ink).withAlpha(0.09F));
    g.fillRoundedRectangle(captureMeter, 4.0F);
    if (nodeCount > 0) {
        const auto proportion =
            static_cast<float>(nodeCount) / static_cast<float>(LivingMemory::maximumNodes);
        g.setGradientFill({juce::Colour(moss).withAlpha(0.82F), captureMeter.getTopLeft(),
                           juce::Colour(coral).withAlpha(0.82F), captureMeter.getTopRight(),
                           false});
        g.fillRoundedRectangle(captureMeter.withWidth(captureMeter.getWidth() * proportion), 4.0F);
    }
    g.setColour(juce::Colour(muted));
    g.setFont(juce::FontOptions(10.0F));
    g.drawText("CAPTURES " + juce::String(nodeCount) + " / " +
                   juce::String(LivingMemory::maximumNodes),
               juce::Rectangle<float>{captureMeter.getX(), captureMeter.getBottom() + 3.0F,
                                      captureMeter.getWidth(), 14.0F},
               juce::Justification::centredLeft);

    const auto* memory = processor_.getParameterTree().getRawParameterValue("memory");
    const auto* temper = processor_.getParameterTree().getRawParameterValue("temper");
    if (memory != nullptr && temper != nullptr) {
        const auto interaction = bounds.reduced(20.0F);
        const auto x =
            interaction.getX() + interaction.getWidth() * std::clamp(memory->load(), 0.0F, 1.0F);
        const auto y =
            interaction.getY() + interaction.getHeight() * std::clamp(temper->load(), 0.0F, 1.0F);
        g.setColour(juce::Colour(gold).withAlpha(0.75F));
        g.drawEllipse(x - 7.0F, y - 7.0F, 14.0F, 14.0F, 1.5F);
        g.fillEllipse(x - 2.0F, y - 2.0F, 4.0F, 4.0F);
    }

    g.setColour(juce::Colour(ink));
    g.setFont(juce::FontOptions(18.0F, juce::Font::bold));
    g.drawText("LIVING MEMORY", bounds.reduced(22.0F).removeFromTop(28.0F),
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(muted));
    g.setFont(juce::FontOptions(12.0F));
    g.drawText("RECENT", bounds.reduced(20.0F).removeFromBottom(20.0F).removeFromLeft(70.0F),
               juce::Justification::centredLeft);
    auto lower = bounds.reduced(20.0F).removeFromBottom(20.0F);
    g.drawText("DEEP", lower.removeFromRight(70.0F), juce::Justification::centredRight);
    g.drawText("STABLE  /  DRAG  /  FERAL", bounds.reduced(20.0F).removeFromTop(22.0F),
               juce::Justification::centredRight);
}

void MemoryField::updateFromPoint(juce::Point<float> point) {
    const auto bounds = getLocalBounds().toFloat().reduced(20.0F);
    const auto x = std::clamp((point.x - bounds.getX()) / bounds.getWidth(), 0.0F, 1.0F);
    const auto y = std::clamp((point.y - bounds.getY()) / bounds.getHeight(), 0.0F, 1.0F);
    if (auto* parameter = processor_.getParameterTree().getParameter("memory"))
        parameter->setValueNotifyingHost(x);
    if (auto* parameter = processor_.getParameterTree().getParameter("temper"))
        parameter->setValueNotifyingHost(y);
    repaint();
}

void MemoryField::mouseDown(const juce::MouseEvent& event) {
    if (!gestureActive_) {
        if (auto* parameter = processor_.getParameterTree().getParameter("memory"))
            parameter->beginChangeGesture();
        if (auto* parameter = processor_.getParameterTree().getParameter("temper"))
            parameter->beginChangeGesture();
        gestureActive_ = true;
    }
    updateFromPoint(event.position);
}
void MemoryField::mouseDrag(const juce::MouseEvent& event) {
    updateFromPoint(event.position);
}
void MemoryField::mouseUp(const juce::MouseEvent& event) {
    updateFromPoint(event.position);
    if (!gestureActive_) return;
    if (auto* parameter = processor_.getParameterTree().getParameter("memory"))
        parameter->endChangeGesture();
    if (auto* parameter = processor_.getParameterTree().getParameter("temper"))
        parameter->endChangeGesture();
    gestureActive_ = false;
}

bool MemoryField::keyPressed(const juce::KeyPress& key) {
    auto* memory = processor_.getParameterTree().getParameter("memory");
    auto* temper = processor_.getParameterTree().getParameter("temper");
    if (memory == nullptr || temper == nullptr) return false;
    const auto step = key.getModifiers().isShiftDown() ? 0.01F : 0.05F;
    if (key == juce::KeyPress::leftKey)
        memory->setValueNotifyingHost(std::max(0.0F, memory->getValue() - step));
    else if (key == juce::KeyPress::rightKey)
        memory->setValueNotifyingHost(std::min(1.0F, memory->getValue() + step));
    else if (key == juce::KeyPress::upKey)
        temper->setValueNotifyingHost(std::max(0.0F, temper->getValue() - step));
    else if (key == juce::KeyPress::downKey)
        temper->setValueNotifyingHost(std::min(1.0F, temper->getValue() + step));
    else
        return false;
    return true;
}

PluginEditor::PluginEditor(PluginProcessor& processor)
    : AudioProcessorEditor(processor), processor_(processor), memoryField_(processor) {
    setOpaque(true);
    setResizable(true, true);
    setResizeLimits(720, 500, 1440, 1000);
    setSize(980, 680);

    title_.setText("ECHOTROPH", juce::dontSendNotification);
    title_.setFont(juce::FontOptions(30.0F, juce::Font::bold));
    title_.setColour(juce::Label::textColourId, juce::Colour(ink));
    title_.setAccessible(true);
    subtitle_.setText("LIVING-MEMORY INSTRUMENT", juce::dontSendNotification);
    subtitle_.setFont(juce::FontOptions(11.0F));
    subtitle_.setColour(juce::Label::textColourId, juce::Colour(muted));

    organism_.addItemList({"Weave", "Murmur", "Graft", "Tide", "Bloom"}, 1);
    organism_.setColour(juce::ComboBox::backgroundColourId, juce::Colour(panelLight));
    organism_.setColour(juce::ComboBox::textColourId, juce::Colour(ink));
    organism_.setTitle("Choose the living-memory organism");
    organismLabel_.setText("ORGANISM", juce::dontSendNotification);
    organismLabel_.setColour(juce::Label::textColourId, juce::Colour(muted));
    organismLabel_.setFont(juce::FontOptions(11.0F, juce::Font::bold));

    addAndMakeVisible(title_);
    addAndMakeVisible(subtitle_);
    addAndMakeVisible(organism_);
    addAndMakeVisible(organismLabel_);
    addAndMakeVisible(memoryField_);
    organismAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        processor_.getParameterTree(), "organism", organism_);

    for (std::size_t i = 0; i < macros_.size(); ++i) {
        styleSlider(macros_[i], macroLabels_[i], macroNames[i]);
        macroAttachments_[i] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                processor_.getParameterTree(), macroIds[i], macros_[i]);
    }

    hold_.setColour(juce::ToggleButton::textColourId, juce::Colour(gold));
    bypass_.setColour(juce::ToggleButton::textColourId, juce::Colour(muted));
    hold_.setTitle("Hold the current memory selection");
    bypass_.setTitle("Return smoothly to the conditioned dry signal");
    addAndMakeVisible(hold_);
    addAndMakeVisible(bypass_);
    holdAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor_.getParameterTree(), "hold", hold_);
    bypassAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor_.getParameterTree(), "bypass", bypass_);

    status_.setText("LISTENING  /  CAPTURES " + juce::String(processor_.visibleMemoryNodes()) +
                        "  /  32 s",
                    juce::dontSendNotification);
    status_.setColour(juce::Label::textColourId, juce::Colour(muted));
    status_.setFont(juce::FontOptions(11.0F));
    safety_.setColour(juce::Label::textColourId, juce::Colour(moss));
    safety_.setFont(juce::FontOptions(11.0F, juce::Font::bold));
    addAndMakeVisible(status_);
    addAndMakeVisible(safety_);
    startTimerHz(15);
}

void PluginEditor::styleSlider(juce::Slider& slider, juce::Label& label, const juce::String& name) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(moss));
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(panelLight));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(coral));
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(ink));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    slider.setName(name);
    slider.setTitle(name + " performance macro");
    label.setText(name, juce::dontSendNotification);
    label.setFont(juce::FontOptions(10.0F, juce::Font::bold));
    label.setColour(juce::Label::textColourId, juce::Colour(muted));
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(slider);
    addAndMakeVisible(label);
}

void PluginEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(background));
    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill({juce::Colour(moss).withAlpha(0.06F), bounds.getTopLeft(),
                       juce::Colour(coral).withAlpha(0.04F), bounds.getBottomRight(), false});
    g.fillAll();
    g.setColour(juce::Colour(panelLight));
    g.drawLine(24.0F, 78.0F, bounds.getRight() - 24.0F, 78.0F, 1.0F);
}

void PluginEditor::resized() {
    auto area = getLocalBounds().reduced(24);
    auto header = area.removeFromTop(48);
    title_.setBounds(header.removeFromLeft(220));
    subtitle_.setBounds(header.removeFromLeft(220).reduced(4, 12));
    auto organismArea = header.removeFromRight(250);
    organismLabel_.setBounds(organismArea.removeFromLeft(72));
    organism_.setBounds(organismArea.reduced(0, 6));
    area.removeFromTop(16);

    auto footer = area.removeFromBottom(36);
    hold_.setBounds(footer.removeFromLeft(90));
    bypass_.setBounds(footer.removeFromLeft(100));
    safety_.setBounds(footer.removeFromRight(150));
    status_.setBounds(footer);
    area.removeFromBottom(8);

    auto knobArea = area.removeFromBottom(std::min(190, area.getHeight() / 3));
    const auto knobWidth = std::max(72, knobArea.getWidth() / 8);
    for (std::size_t i = 0; i < macros_.size(); ++i) {
        auto cell =
            knobArea.removeFromLeft(i + 1 == macros_.size() ? knobArea.getWidth() : knobWidth);
        macroLabels_[i].setBounds(cell.removeFromTop(22));
        macros_[i].setBounds(cell.reduced(2));
    }
    area.removeFromBottom(12);
    memoryField_.setBounds(area);
}

void PluginEditor::timerCallback() {
    memoryField_.repaint();
    status_.setText("LISTENING  /  CAPTURES " + juce::String(processor_.visibleMemoryNodes()) +
                        "  /  32 s",
                    juce::dontSendNotification);
    const auto reduction = processor_.safetyReductionDb();
    safety_.setText(reduction > 0.05F ? "SAFE  -" + juce::String(reduction, 1) + " dB"
                                      : "SAFE  READY",
                    juce::dontSendNotification);
    safety_.setColour(juce::Label::textColourId, juce::Colour(reduction > 0.05F ? coral : moss));
}

} // namespace echotroph
