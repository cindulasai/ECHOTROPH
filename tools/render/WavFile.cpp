#include "render/WavFile.h"

#include "core/Finite.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>
#include <fstream>
#include <limits>

namespace echotroph {
namespace {

template <typename T> [[nodiscard]] bool readLittle(std::istream& stream, T& value) {
    std::array<unsigned char, sizeof(T)> bytes{};
    if (!stream.read(reinterpret_cast<char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size())))
        return false;
    value = {};
    for (std::size_t i = 0; i < bytes.size(); ++i)
        value |= static_cast<T>(static_cast<T>(bytes[i]) << (i * 8U));
    return true;
}

template <typename T> void writeLittle(std::ostream& stream, T value) {
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        const auto byte = static_cast<unsigned char>((value >> (i * 8U)) & static_cast<T>(0xff));
        stream.put(static_cast<char>(byte));
    }
}

[[nodiscard]] bool readId(std::istream& stream, const char* expected) {
    std::array<char, 4> id{};
    return static_cast<bool>(stream.read(id.data(), 4)) && std::memcmp(id.data(), expected, 4) == 0;
}

void writeId(std::ostream& stream, const char* id) {
    stream.write(id, 4);
}

} // namespace

std::optional<WavAudio> readWav(const std::filesystem::path& path) {
    std::ifstream stream(path, std::ios::binary);
    std::uint32_t riffSize{};
    if (!stream || !readId(stream, "RIFF") || !readLittle(stream, riffSize) ||
        !readId(stream, "WAVE"))
        return std::nullopt;

    std::uint16_t format{};
    std::uint16_t channels{};
    std::uint32_t sampleRate{};
    std::uint16_t bits{};
    std::vector<unsigned char> data;

    while (stream && (!format || data.empty())) {
        std::array<char, 4> id{};
        std::uint32_t size{};
        if (!stream.read(id.data(), 4) || !readLittle(stream, size) || size > 1'073'741'824U) break;
        if (std::memcmp(id.data(), "fmt ", 4) == 0) {
            std::uint32_t byteRate{};
            std::uint16_t blockAlign{};
            if (size < 16 || !readLittle(stream, format) || !readLittle(stream, channels) ||
                !readLittle(stream, sampleRate) || !readLittle(stream, byteRate) ||
                !readLittle(stream, blockAlign) || !readLittle(stream, bits))
                return std::nullopt;
            stream.seekg(static_cast<std::streamoff>(size - 16), std::ios::cur);
        } else if (std::memcmp(id.data(), "data", 4) == 0) {
            data.resize(size);
            if (!stream.read(reinterpret_cast<char*>(data.data()),
                             static_cast<std::streamsize>(size)))
                return std::nullopt;
        } else {
            stream.seekg(static_cast<std::streamoff>(size), std::ios::cur);
        }
        if ((size & 1U) != 0) stream.seekg(1, std::ios::cur);
    }

    if (channels == 0 || channels > 2 || sampleRate == 0 || data.empty()) return std::nullopt;
    const auto bytesPerSample = static_cast<std::size_t>(bits / 8U);
    if (bytesPerSample == 0 || data.size() % (bytesPerSample * channels) != 0) return std::nullopt;

    WavAudio result{sampleRate, channels, {}};
    result.interleaved.reserve(data.size() / bytesPerSample);
    for (std::size_t offset = 0; offset < data.size(); offset += bytesPerSample) {
        float sample{};
        if (format == 3 && bits == 32) {
            std::uint32_t raw{};
            std::memcpy(&raw, data.data() + offset, sizeof(raw));
            sample = std::bit_cast<float>(raw);
        } else if (format == 1 && bits == 16) {
            const auto raw = static_cast<std::int16_t>(
                static_cast<std::uint16_t>(data[offset]) |
                static_cast<std::uint16_t>(static_cast<std::uint16_t>(data[offset + 1]) << 8U));
            sample = static_cast<float>(raw) / 32768.0F;
        } else {
            return std::nullopt;
        }
        result.interleaved.push_back(sanitizeFinite(sample));
    }
    return result;
}

bool writeFloatWav(const std::filesystem::path& path, const WavAudio& audio) {
    if (audio.channels == 0 || audio.channels > 2 || audio.sampleRate == 0 ||
        audio.interleaved.empty() || audio.interleaved.size() % audio.channels != 0 ||
        audio.interleaved.size() > (std::numeric_limits<std::uint32_t>::max() / sizeof(float)))
        return false;
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) return false;
    const auto dataBytes = static_cast<std::uint32_t>(audio.interleaved.size() * sizeof(float));
    writeId(stream, "RIFF");
    writeLittle(stream, 36U + dataBytes);
    writeId(stream, "WAVE");
    writeId(stream, "fmt ");
    writeLittle(stream, 16U);
    writeLittle<std::uint16_t>(stream, 3U);
    writeLittle(stream, audio.channels);
    writeLittle(stream, audio.sampleRate);
    writeLittle(stream, audio.sampleRate * static_cast<std::uint32_t>(audio.channels) * 4U);
    writeLittle<std::uint16_t>(stream, static_cast<std::uint16_t>(audio.channels * 4U));
    writeLittle<std::uint16_t>(stream, 32U);
    writeId(stream, "data");
    writeLittle(stream, dataBytes);
    for (auto sample : audio.interleaved) {
        sample = sanitizeFinite(sample);
        writeLittle(stream, std::bit_cast<std::uint32_t>(sample));
    }
    return static_cast<bool>(stream);
}

} // namespace echotroph
