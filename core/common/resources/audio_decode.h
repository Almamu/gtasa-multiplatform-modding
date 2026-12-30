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

struct CPcm {
  uint32_t m_nRate = 0;
  int m_nChannels = 0;            // 1 or 2
  std::vector<int16_t> m_Samples; // interleaved
  long m_nLoopStart = -1;         // in frames; -1 for none
  size_t Frames() const {
    return m_nChannels ? m_Samples.size() / size_t(m_nChannels) : 0;
  }
};

// Any of the formats above, from memory; nothing (with the reason) for anything
// else.
std::optional<CPcm> DecodeAudio(const std::vector<uint8_t> &bytes,
                                std::string *pError);
std::optional<CPcm> DecodeAudioFile(const std::filesystem::path &file,
                                    std::string *pError);

CPcm ToMono(const CPcm &pcm);
CPcm ToStereo(const CPcm &pcm);

// A 16-bit PCM WAV file's bytes (for the track cache: the game's WAV decoder
// reads them).
std::vector<uint8_t> EncodeWav(const CPcm &pcm);

} // namespace gtasamf::resources
