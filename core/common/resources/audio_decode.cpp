// Spec 008: decoding packs' audio (research R11).
#include "common/resources/audio_decode.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>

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

std::uint32_t u32(const std::uint8_t *p) {
  return p[0] | (p[1] << 8) | (p[2] << 16) | (std::uint32_t(p[3]) << 24);
}
std::uint16_t u16(const std::uint8_t *p) {
  return static_cast<std::uint16_t>(p[0] | (p[1] << 8));
}

constexpr std::size_t kMaxSamples =
    48000u * 2u * 60u * 15u; // 15 minutes of 48 kHz stereo

std::optional<Pcm> decode_wav(const std::vector<std::uint8_t> &b,
                              std::string *error) {
  auto fail = [&](const char *why) -> std::optional<Pcm> {
    if (error)
      *error = why;
    return std::nullopt;
  };
  if (b.size() < 12 || std::memcmp(b.data(), "RIFF", 4) != 0 ||
      std::memcmp(b.data() + 8, "WAVE", 4) != 0)
    return fail("not a WAV file");
  std::uint16_t format = 0, channels = 0, bits = 0;
  std::uint32_t rate = 0;
  const std::uint8_t *data = nullptr;
  std::size_t data_size = 0;
  long loop = -1;
  std::size_t pos = 12;
  while (pos + 8 <= b.size()) {
    const std::uint8_t *chunk = b.data() + pos;
    const std::uint32_t size = u32(chunk + 4);
    if (pos + 8 + size > b.size() && std::memcmp(chunk, "data", 4) != 0)
      break;
    const std::size_t avail = std::min<std::size_t>(size, b.size() - pos - 8);
    if (std::memcmp(chunk, "fmt ", 4) == 0 && avail >= 16) {
      format = u16(chunk + 8);
      channels = u16(chunk + 10);
      rate = u32(chunk + 12);
      bits = u16(chunk + 22);
    } else if (std::memcmp(chunk, "data", 4) == 0) {
      data = chunk + 8;
      data_size = avail;
    } else if (std::memcmp(chunk, "smpl", 4) == 0 && avail >= 36 + 24 &&
               u32(chunk + 8 + 28) > 0) {
      loop = static_cast<long>(
          u32(chunk + 8 + 36 + 8)); // the first loop's start, in frames
    }
    pos += 8 + size + (size & 1);
  }
  if (format != 1)
    return fail("WAV isn't PCM");
  if (channels != 1 && channels != 2)
    return fail("WAV isn't mono or stereo");
  if (bits != 8 && bits != 16)
    return fail("WAV isn't 8- or 16-bit");
  if (!data || rate == 0)
    return fail("WAV has no data");
  Pcm pcm;
  pcm.rate = rate;
  pcm.channels = channels;
  pcm.loop_start = loop;
  const std::size_t count = bits == 16 ? data_size / 2 : data_size;
  if (count > kMaxSamples)
    return fail("WAV too long");
  pcm.samples.resize(count);
  for (std::size_t i = 0; i < count; ++i)
    pcm.samples[i] = bits == 16
                         ? static_cast<std::int16_t>(u16(data + 2 * i))
                         : static_cast<std::int16_t>((int(data[i]) - 128) << 8);
  return pcm;
}

std::optional<Pcm> decode_ogg(const std::vector<std::uint8_t> &b,
                              std::string *error) {
  int channels = 0, rate = 0;
  short *out = nullptr;
  const int frames = stb_vorbis_decode_memory(
      b.data(), static_cast<int>(b.size()), &channels, &rate, &out);
  if (frames <= 0 || !out) {
    if (error)
      *error = "Ogg Vorbis couldn't be decoded";
    return std::nullopt;
  }
  Pcm pcm;
  pcm.rate = static_cast<std::uint32_t>(rate);
  if (channels > 2) { // more than stereo: the first two channels
    pcm.channels = 2;
    pcm.samples.resize(std::size_t(frames) * 2);
    for (int f = 0; f < frames; ++f) {
      pcm.samples[2 * std::size_t(f)] = out[std::size_t(f) * channels];
      pcm.samples[2 * std::size_t(f) + 1] = out[std::size_t(f) * channels + 1];
    }
  } else {
    pcm.channels = channels;
    pcm.samples.assign(out, out + std::size_t(frames) * std::size_t(channels));
  }
  std::free(out);
  if (pcm.samples.size() > kMaxSamples) {
    if (error)
      *error = "Ogg Vorbis too long";
    return std::nullopt;
  }
  return pcm;
}

} // namespace

std::optional<Pcm> decode_audio(const std::vector<std::uint8_t> &bytes,
                                std::string *error) {
  if (bytes.size() >= 4 && std::memcmp(bytes.data(), "OggS", 4) == 0)
    return decode_ogg(bytes, error);
  return decode_wav(bytes, error);
}

std::optional<Pcm> decode_audio_file(const std::filesystem::path &file,
                                     std::string *error) {
  std::ifstream f(file, std::ios::binary);
  if (!f) {
    if (error)
      *error = "can't be read";
    return std::nullopt;
  }
  std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                                  std::istreambuf_iterator<char>());
  return decode_audio(bytes, error);
}

Pcm to_mono(const Pcm &pcm) {
  if (pcm.channels != 2)
    return pcm;
  Pcm m;
  m.rate = pcm.rate;
  m.channels = 1;
  m.loop_start = pcm.loop_start;
  m.samples.resize(pcm.frames());
  for (std::size_t i = 0; i < m.samples.size(); ++i)
    m.samples[i] = static_cast<std::int16_t>(
        (int(pcm.samples[2 * i]) + int(pcm.samples[2 * i + 1])) / 2);
  return m;
}

Pcm to_stereo(const Pcm &pcm) {
  if (pcm.channels != 1)
    return pcm;
  Pcm s;
  s.rate = pcm.rate;
  s.channels = 2;
  s.loop_start = pcm.loop_start;
  s.samples.resize(pcm.samples.size() * 2);
  for (std::size_t i = 0; i < pcm.samples.size(); ++i)
    s.samples[2 * i] = s.samples[2 * i + 1] = pcm.samples[i];
  return s;
}

std::vector<std::uint8_t> encode_wav(const Pcm &pcm) {
  std::vector<std::uint8_t> out;
  auto put32 = [&](std::uint32_t v) {
    for (int i = 0; i < 4; ++i)
      out.push_back(std::uint8_t(v >> (8 * i)));
  };
  auto put16 = [&](std::uint16_t v) {
    out.push_back(std::uint8_t(v));
    out.push_back(std::uint8_t(v >> 8));
  };
  const std::uint32_t data = std::uint32_t(pcm.samples.size() * 2);
  out.insert(out.end(), {'R', 'I', 'F', 'F'});
  put32(36 + data);
  out.insert(out.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
  put32(16);
  put16(1);
  put16(std::uint16_t(pcm.channels));
  put32(pcm.rate);
  put32(pcm.rate * std::uint32_t(pcm.channels) * 2);
  put16(std::uint16_t(pcm.channels * 2));
  put16(16);
  out.insert(out.end(), {'d', 'a', 't', 'a'});
  put32(data);
  for (std::int16_t s : pcm.samples)
    put16(static_cast<std::uint16_t>(s));
  return out;
}

} // namespace gtasamf::resources
