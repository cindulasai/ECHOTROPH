#include "fixtures/FixtureGenerator.h"
#include "render/WavFile.h"

#include <cstdint>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: echotroph_make_fixtures <output.wav>\n";
        return 2;
    }
    constexpr std::uint32_t sampleRate = 48'000;
    constexpr auto seconds = 12;
    echotroph::FixtureGenerator generator(sampleRate, 42);
    echotroph::WavAudio audio{sampleRate, 1, {}};
    audio.interleaved.resize(static_cast<std::size_t>(sampleRate) * seconds);
    for (std::size_t i = 0; i < audio.interleaved.size(); ++i)
        audio.interleaved[i] =
            generator
                .sample(echotroph::FixtureKind::sustainedLyraLike, static_cast<std::int64_t>(i))
                .left;
    if (!echotroph::writeFloatWav(argv[1], audio)) {
        std::cerr << "failed to write fixture\n";
        return 1;
    }
    return 0;
}
