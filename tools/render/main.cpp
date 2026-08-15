#include "engine/EchotrophEngine.h"
#include "render/WavFile.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {
std::optional<echotroph::OrganismId> organismFrom(std::string_view name) {
    if (name == "weave") return echotroph::OrganismId::weave;
    if (name == "murmur") return echotroph::OrganismId::murmur;
    if (name == "graft") return echotroph::OrganismId::graft;
    if (name == "tide") return echotroph::OrganismId::tide;
    if (name == "bloom") return echotroph::OrganismId::bloom;
    return std::nullopt;
}
} // namespace

int main(int argc, char** argv) {
    std::filesystem::path inputPath;
    std::filesystem::path outputPath;
    std::filesystem::path reportPath;
    auto organism = echotroph::OrganismId::weave;
    for (int i = 1; i < argc; ++i) {
        const std::string_view argument(argv[i]);
        if (argument == "--input" && i + 1 < argc)
            inputPath = argv[++i];
        else if (argument == "--output" && i + 1 < argc)
            outputPath = argv[++i];
        else if (argument == "--report" && i + 1 < argc)
            reportPath = argv[++i];
        else if (argument == "--organism" && i + 1 < argc) {
            const auto parsed = organismFrom(argv[++i]);
            if (!parsed) {
                std::cerr << "unknown organism\n";
                return 2;
            }
            organism = *parsed;
        } else {
            std::cerr << "unknown or incomplete argument: " << argument << '\n';
            return 2;
        }
    }
    if (inputPath.empty() || outputPath.empty()) {
        std::cerr << "usage: echotroph_render --input in.wav --output out.wav "
                     "[--organism weave|murmur|graft|tide|bloom] [--report report.json]\n";
        return 2;
    }
    const auto input = echotroph::readWav(inputPath);
    if (!input) {
        std::cerr << "could not read input WAV\n";
        return 1;
    }
    const auto frames = input->interleaved.size() / input->channels;
    std::vector<float> left(frames), right(frames), outputLeft(frames), outputRight(frames);
    for (std::size_t i = 0; i < frames; ++i) {
        left[i] = input->interleaved[i * input->channels];
        right[i] = input->channels == 2 ? input->interleaved[i * 2 + 1] : left[i];
    }
    echotroph::EchotrophEngine engine;
    if (!engine.prepare({static_cast<double>(input->sampleRate), 512, input->channels, 2, 32.0})) {
        std::cerr << "engine preparation failed\n";
        return 1;
    }
    engine.setParameter(echotroph::ParameterId::organism, static_cast<float>(organism) / 4.0F);
    for (std::size_t position = 0; position < frames;) {
        const auto count = std::min<std::size_t>(512, frames - position);
        engine.process(left.data() + position, right.data() + position,
                       outputLeft.data() + position, outputRight.data() + position, count);
        position += count;
    }
    echotroph::WavAudio output{input->sampleRate, 2, {}};
    output.interleaved.resize(frames * 2);
    float peak = 0.0F;
    for (std::size_t i = 0; i < frames; ++i) {
        output.interleaved[i * 2] = outputLeft[i];
        output.interleaved[i * 2 + 1] = outputRight[i];
        peak = std::max({peak, std::abs(outputLeft[i]), std::abs(outputRight[i])});
    }
    if (!echotroph::writeFloatWav(outputPath, output)) {
        std::cerr << "could not write output WAV\n";
        return 1;
    }
    if (!reportPath.empty()) {
        std::ofstream report(reportPath, std::ios::trunc);
        report << "{\n  \"product\": \"ECHOTROPH\",\n  \"version\": \"0.1.0\",\n"
               << "  \"sample_rate\": " << input->sampleRate << ",\n  \"frames\": " << frames
               << ",\n  \"peak\": " << peak
               << ",\n  \"safety_gain_reduction_db\": " << engine.safetyGainReductionDb()
               << ",\n  \"invalid_input_samples\": " << engine.invalidInputSamples() << "\n}\n";
        if (!report) {
            std::cerr << "could not write report\n";
            return 1;
        }
    }
    return 0;
}
