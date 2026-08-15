#include "render/WavFile.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <filesystem>

using Catch::Approx;

TEST_CASE("float WAV round trip preserves stereo samples", "[renderer][wav]") {
    const auto path = std::filesystem::temp_directory_path() / "echotroph-wav-roundtrip.wav";
    echotroph::WavAudio source;
    source.sampleRate = 48'000;
    source.channels = 2;
    source.interleaved = {0.0F, 0.1F, -0.2F, 0.3F, 0.7F, -0.8F};
    REQUIRE(echotroph::writeFloatWav(path, source));
    const auto restored = echotroph::readWav(path);
    REQUIRE(restored.has_value());
    REQUIRE(restored->sampleRate == 48'000);
    REQUIRE(restored->channels == 2);
    REQUIRE(restored->interleaved.size() == source.interleaved.size());
    for (std::size_t i = 0; i < source.interleaved.size(); ++i)
        REQUIRE(restored->interleaved[i] == Approx(source.interleaved[i]).margin(1.0e-7F));
    std::filesystem::remove(path);
}

TEST_CASE("WAV reader rejects invalid containers", "[renderer][wav]") {
    const auto path = std::filesystem::temp_directory_path() / "echotroph-invalid.wav";
    REQUIRE_FALSE(echotroph::readWav(path).has_value());
}
