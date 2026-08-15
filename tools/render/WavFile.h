#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace echotroph {

struct WavAudio final {
    std::uint32_t sampleRate{};
    std::uint16_t channels{};
    std::vector<float> interleaved;
};

[[nodiscard]] std::optional<WavAudio> readWav(const std::filesystem::path& path);
[[nodiscard]] bool writeFloatWav(const std::filesystem::path& path, const WavAudio& audio);

} // namespace echotroph
