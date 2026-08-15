#include "plugin/PluginProcessor.h"

#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <set>

#ifndef ECHOTROPH_UI_SNAPSHOT_PATH
#error ECHOTROPH_UI_SNAPSHOT_PATH must name the generated UI evidence image
#endif

TEST_CASE("editor renders a scalable non-blank control surface", "[plugin][ui]") {
    juce::ScopedJuceInitialiser_GUI juceInitialiser;
    echotroph::PluginProcessor processor;
    processor.setPlayConfigDetails(2, 2, 48'000.0, 512);
    processor.prepareToPlay(48'000.0, 512);

    juce::AudioBuffer<float> audio(2, 4'096);
    for (int sample = 0; sample < audio.getNumSamples(); ++sample) {
        const auto value = static_cast<float>(0.22 * std::sin(static_cast<double>(sample) * 0.051));
        audio.setSample(0, sample, value);
        audio.setSample(1, sample, value * 0.83F);
    }
    juce::MidiBuffer midi;
    processor.processBlock(audio, midi);

    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
    REQUIRE(editor != nullptr);
    editor->setSize(980, 680);
    editor->resized();
    const auto image = editor->createComponentSnapshot(editor->getLocalBounds());
    REQUIRE(image.isValid());
    REQUIRE(image.getWidth() == 980);
    REQUIRE(image.getHeight() == 680);

    std::set<juce::uint32> sampledColours;
    for (int y = 0; y < image.getHeight(); y += 32)
        for (int x = 0; x < image.getWidth(); x += 32)
            sampledColours.insert(image.getPixelAt(x, y).getARGB());
    REQUIRE(sampledColours.size() >= 8);

    const juce::File output(ECHOTROPH_UI_SNAPSHOT_PATH);
    REQUIRE(output.getParentDirectory().createDirectory().wasOk());
    REQUIRE((!output.existsAsFile() || output.deleteFile()));
    auto stream = output.createOutputStream();
    REQUIRE(stream != nullptr);
    juce::PNGImageFormat png;
    REQUIRE(png.writeImageToStream(image, *stream));
}
