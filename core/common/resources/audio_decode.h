// Decoding packs' audio (spec 008, research R11): WAV (PCM 8/16-bit, mono or
// stereo, any rate; the smpl chunk's first loop) and Ogg Vorbis (stb_vorbis)
// into 16-bit PCM. Sounds become mono (the game's banks are), tracks stereo
// (the game's streaming channel is).
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace gtasamf::resources {

struct Pcm {
  std::uint32_t rate = 0;
  int channels = 0;                  // 1 or 2
  std::vector<std::int16_t> samples; // interleaved
  long loop_start = -1;              // in frames; -1 for none
  std::size_t frames() const {
    return channels ? samples.size() / std::size_t(channels) : 0;
  }
};

// Any of the formats above, from memory; nothing (with the reason) for anything
// else.
std::optional<Pcm> decode_audio(const std::vector<std::uint8_t> &bytes,
                                std::string *error);
std::optional<Pcm> decode_audio_file(const std::filesystem::path &file,
                                     std::string *error);

Pcm to_mono(const Pcm &pcm);
Pcm to_stereo(const Pcm &pcm);

// A 16-bit PCM WAV file's bytes (for the track cache: the game's WAV decoder
// reads them).
std::vector<std::uint8_t> encode_wav(const Pcm &pcm);

} // namespace gtasamf::resources
