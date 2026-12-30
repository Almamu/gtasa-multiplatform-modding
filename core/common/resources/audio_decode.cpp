// Spec 008: decoding packs' audio (research R11).
#include "common/resources/audio_decode.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <memory>

// stb_vorbis, compiled here once (third_party/stb/README.md): from memory only
#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#if defined(_MSC_VER)
#pragma warning(push, 0)
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wall"
#pragma GCC diagnostic ignored "-Wextra"
#endif
// stb_vorbis ships as one .c file, built into this unit
// (third_party/stb/README.md) NOLINTNEXTLINE(bugprone-suspicious-include)
#include "stb_vorbis.c"
#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
// stb_vorbis defines short macro names in the global namespace; none of them
// are used below
#undef L
#undef C
#undef R

namespace gtasamf::resources {
namespace {

uint32_t U32(const uint8_t *p_) {
  return p_[0] | (p_[1] << 8) | (p_[2] << 16) | (uint32_t(p_[3]) << 24);
}
uint16_t U16(const uint8_t *p_) {
  return static_cast<uint16_t>(p_[0] | (p_[1] << 8));
}

constexpr size_t MAX_SAMPLES =
    48000u * 2u * 60u * 15u; // 15 minutes of 48 kHz stereo

std::optional<CPcm> DecodeWav(const std::vector<uint8_t> &b,
                              std::string *pError) {
  auto fail = [&](const char *pWhy) -> std::optional<CPcm> {
    if (pError)
      *pError = pWhy;
    return std::nullopt;
  };
  if (b.size() < 12 || std::memcmp(b.data(), "RIFF", 4) != 0 ||
      std::memcmp(b.data() + 8, "WAVE", 4) != 0)
    return fail("not a WAV file");
  uint16_t format = 0, channels = 0, bits = 0;
  uint32_t rate = 0;
  const uint8_t *pData = nullptr;
  size_t dataSize = 0;
  long loop = -1;
  size_t pos = 12;
  while (pos + 8 <= b.size()) {
    const uint8_t *pChunk = b.data() + pos;
    const uint32_t size = U32(pChunk + 4);
    if (pos + 8 + size > b.size() && std::memcmp(pChunk, "data", 4) != 0)
      break;
    const size_t avail = std::min<size_t>(size, b.size() - pos - 8);
    if (std::memcmp(pChunk, "fmt ", 4) == 0 && avail >= 16) {
      format = U16(pChunk + 8);
      channels = U16(pChunk + 10);
      rate = U32(pChunk + 12);
      bits = U16(pChunk + 22);
    } else if (std::memcmp(pChunk, "data", 4) == 0) {
      pData = pChunk + 8;
      dataSize = avail;
    } else if (std::memcmp(pChunk, "smpl", 4) == 0 && avail >= 36 + 24 &&
               U32(pChunk + 8 + 28) > 0) {
      loop = static_cast<long>(
          U32(pChunk + 8 + 36 + 8)); // the first loop's start, in frames
    }
    pos += 8 + size + (size & 1);
  }
  if (format != 1)
    return fail("WAV isn't PCM");
  if (channels != 1 && channels != 2)
    return fail("WAV isn't mono or stereo");
  if (bits != 8 && bits != 16)
    return fail("WAV isn't 8- or 16-bit");
  if (!pData || rate == 0)
    return fail("WAV has no data");
  CPcm pcm;
  pcm.m_nRate = rate;
  pcm.m_nChannels = channels;
  pcm.m_nLoopStart = loop;
  const size_t count = bits == 16 ? dataSize / 2 : dataSize;
  if (count > MAX_SAMPLES)
    return fail("WAV too long");
  pcm.m_Samples.resize(count);
  for (size_t i = 0; i < count; ++i)
    pcm.m_Samples[i] = bits == 16
                           ? static_cast<int16_t>(U16(pData + 2 * i))
                           : static_cast<int16_t>((int(pData[i]) - 128) << 8);
  return pcm;
}

std::optional<CPcm> DecodeOgg(const std::vector<uint8_t> &b,
                              std::string *pError) {
  int channels = 0, rate = 0;
  short *pOut = nullptr;
  const int frames = stb_vorbis_decode_memory(
      b.data(), static_cast<int>(b.size()), &channels, &rate, &pOut);
  // stb_vorbis mallocs the samples; freed on every path, a failed decode's too
  const std::unique_ptr<short, decltype(&std::free)> owned(pOut, &std::free);
  if (frames <= 0 || !pOut) {
    if (pError)
      *pError = "Ogg Vorbis couldn't be decoded";
    return std::nullopt;
  }
  CPcm pcm;
  pcm.m_nRate = static_cast<uint32_t>(rate);
  if (channels > 2) { // more than stereo: the first two channels
    pcm.m_nChannels = 2;
    pcm.m_Samples.resize(size_t(frames) * 2);
    for (int f = 0; f < frames; ++f) {
      pcm.m_Samples[2 * size_t(f)] = pOut[size_t(f) * channels];
      pcm.m_Samples[2 * size_t(f) + 1] = pOut[size_t(f) * channels + 1];
    }
  } else {
    pcm.m_nChannels = channels;
    pcm.m_Samples.assign(pOut, pOut + size_t(frames) * size_t(channels));
  }
  if (pcm.m_Samples.size() > MAX_SAMPLES) {
    if (pError)
      *pError = "Ogg Vorbis too long";
    return std::nullopt;
  }
  return pcm;
}

} // namespace

std::optional<CPcm> DecodeAudio(const std::vector<uint8_t> &bytes,
                                std::string *pError) {
  if (bytes.size() >= 4 && std::memcmp(bytes.data(), "OggS", 4) == 0)
    return DecodeOgg(bytes, pError);
  return DecodeWav(bytes, pError);
}

std::optional<CPcm> DecodeAudioFile(const std::filesystem::path &file,
                                    std::string *pError) {
  std::ifstream f(file, std::ios::binary);
  if (!f) {
    if (pError)
      *pError = "can't be read";
    return std::nullopt;
  }
  std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                             std::istreambuf_iterator<char>());
  return DecodeAudio(bytes, pError);
}

CPcm ToMono(const CPcm &pcm) {
  if (pcm.m_nChannels != 2)
    return pcm;
  CPcm m;
  m.m_nRate = pcm.m_nRate;
  m.m_nChannels = 1;
  m.m_nLoopStart = pcm.m_nLoopStart;
  m.m_Samples.resize(pcm.Frames());
  for (size_t i = 0; i < m.m_Samples.size(); ++i)
    m.m_Samples[i] = static_cast<int16_t>(
        (int(pcm.m_Samples[2 * i]) + int(pcm.m_Samples[2 * i + 1])) / 2);
  return m;
}

CPcm ToStereo(const CPcm &pcm) {
  if (pcm.m_nChannels != 1)
    return pcm;
  CPcm s;
  s.m_nRate = pcm.m_nRate;
  s.m_nChannels = 2;
  s.m_nLoopStart = pcm.m_nLoopStart;
  s.m_Samples.resize(pcm.m_Samples.size() * 2);
  for (size_t i = 0; i < pcm.m_Samples.size(); ++i)
    s.m_Samples[2 * i] = s.m_Samples[2 * i + 1] = pcm.m_Samples[i];
  return s;
}

std::vector<uint8_t> EncodeWav(const CPcm &pcm) {
  std::vector<uint8_t> out;
  auto put32 = [&](uint32_t v) {
    for (int i = 0; i < 4; ++i)
      out.push_back(uint8_t(v >> (8 * i)));
  };
  auto put16 = [&](uint16_t v) {
    out.push_back(uint8_t(v));
    out.push_back(uint8_t(v >> 8));
  };
  const uint32_t data = uint32_t(pcm.m_Samples.size() * 2);
  out.insert(out.end(), {'R', 'I', 'F', 'F'});
  put32(36 + data);
  out.insert(out.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
  put32(16);
  put16(1);
  put16(uint16_t(pcm.m_nChannels));
  put32(pcm.m_nRate);
  put32(pcm.m_nRate * uint32_t(pcm.m_nChannels) * 2);
  put16(uint16_t(pcm.m_nChannels * 2));
  put16(16);
  out.insert(out.end(), {'d', 'a', 't', 'a'});
  put32(data);
  for (int16_t s : pcm.m_Samples)
    put16(static_cast<uint16_t>(s));
  return out;
}

} // namespace gtasamf::resources
