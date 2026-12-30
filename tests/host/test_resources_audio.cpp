// 008 T029-T031: decoding packs' audio, the game's lookup files, the track
// cache.
#include "doctest.h"

#include <cstring>
#include <fstream>

#include "common/resources/audio_decode.h"
#include "common/resources/audio_overrides.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::CScratch;

namespace {

CPcm Tone(int channels, uint32_t rate, size_t frames) {
  CPcm p;
  p.m_nRate = rate;
  p.m_nChannels = channels;
  for (size_t i = 0; i < frames * size_t(channels); ++i)
    p.m_Samples.push_back(int16_t(i * 37));
  return p;
}

void Put32(std::vector<uint8_t> &b, uint32_t v) {
  for (int i = 0; i < 4; ++i)
    b.push_back(uint8_t(v >> (8 * i)));
}

std::vector<uint8_t> Name(const char *pN, size_t stride) {
  std::vector<uint8_t> b(stride, 0);
  std::memcpy(b.data(), pN, std::strlen(pN));
  return b;
}

std::vector<uint8_t>
Lookup(std::initializer_list<std::pair<int, uint32_t>> items) {
  std::vector<uint8_t> b;
  for (auto [pak, off] : items) {
    b.push_back(uint8_t(pak));
    b.insert(b.end(), 3, 0);
    Put32(b, off);
    Put32(b, 100);
  }
  return b;
}

} // namespace

TEST_CASE(
    "audio: WAV round trip, mono and stereo, 8-bit, the smpl loop, refusals") {
  CPcm st = Tone(2, 22050, 100);
  auto bytes = EncodeWav(st);
  auto back = DecodeAudio(bytes, nullptr);
  REQUIRE(back);
  CHECK(back->m_nChannels == 2);
  CHECK(back->m_nRate == 22050);
  CHECK(back->m_Samples == st.m_Samples);
  CHECK(ToMono(*back).m_nChannels == 1);
  CHECK(ToMono(*back).Frames() == 100);
  CHECK(ToStereo(ToMono(*back)).m_Samples.size() == 200);

  // 8-bit mono with a smpl chunk looping at frame 40
  std::vector<uint8_t> w = {'R', 'I', 'F', 'F', 0,   0,   0,   0,
                            'W', 'A', 'V', 'E', 'f', 'm', 't', ' '};
  Put32(w, 16);
  w.insert(w.end(), {1, 0, 1, 0});
  Put32(w, 8000);
  Put32(w, 8000);
  w.insert(w.end(), {1, 0, 8, 0});
  w.insert(w.end(), {'s', 'm', 'p', 'l'});
  Put32(w, 36 + 24);
  for (int i = 0; i < 7; ++i)
    Put32(w, 0);
  Put32(w, 1); // loops
  Put32(w, 0);
  Put32(w, 0);  // cue id
  Put32(w, 0);  // type
  Put32(w, 40); // start
  Put32(w, 99);
  Put32(w, 0);
  Put32(w, 0);
  w.insert(w.end(), {'d', 'a', 't', 'a'});
  Put32(w, 4);
  w.insert(w.end(), {128, 255, 0, 128});
  auto m = DecodeAudio(w, nullptr);
  REQUIRE(m);
  CHECK(m->m_nChannels == 1);
  CHECK(m->m_nLoopStart == 40);
  REQUIRE(m->m_Samples.size() == 4);
  CHECK(m->m_Samples[0] == 0);
  CHECK(m->m_Samples[2] == -32768);

  std::string err;
  CHECK_FALSE(DecodeAudio({'n', 'o', 'p', 'e'}, &err));
  CHECK(err == "not a WAV file");
  CHECK_FALSE(DecodeAudio({'O', 'g', 'g', 'S', 0, 0}, &err));
  CHECK(err == "Ogg Vorbis couldn't be decoded");
}

TEST_CASE("audio: the game's lookup files name sounds and tracks by pak and "
          "file order") {
  std::vector<uint8_t> paks = Name("GENRL", 52), more = Name("SPC_EA", 52);
  paks.insert(paks.end(), more.begin(), more.end());
  // banks 0..3: genrl@200, spc_ea@0, genrl@0, genrl@100 → genrl 3, spc_ea 1,
  // genrl 1, genrl 2
  auto banks = Lookup({{0, 200}, {1, 0}, {0, 0}, {0, 100}});
  std::vector<uint8_t> strm = Name("CH", 16);
  auto tracks = Lookup({{0, 500}, {0, 0}});
  CAudioKeys k;
  k.LoadBytes(paks, banks, strm, tracks);
  CHECK(k.Banks() == 4);
  CHECK(k.SoundKey(0, 11) == "sfx|genrl|3|12");
  CHECK(k.SoundKey(1, 0) == "sfx|spc_ea|1|1");
  CHECK(k.SoundKey(3, 4) == "sfx|genrl|2|5");
  CHECK(k.SoundKey(9, 0).empty());
  CHECK(k.TrackKey(0) == "stream|ch|2");
  CHECK(k.TrackKey(1) == "stream|ch|1");
  CHECK(k.TrackKey(2).empty());
}

TEST_CASE("audio: a pack's sound and track served; the track cached as WAV") {
  CScratch s;
  auto wav = EncodeWav(Tone(2, 32000, 64));
  std::string bytes(wav.begin(), wav.end());
  s.Write("packs/p/audio/sfx/GENRL/Bank_001/sound_002.wav", bytes);
  s.Write("packs/p/audio/streams/CH/Track_001.wav", bytes);
  auto idx = BuildIndex(Discover(s.m_Root / "packs", {}), {{"p", true}});
  REQUIRE(idx->Find("sfx|genrl|1|2"));
  CAudioKeys k;
  k.LoadBytes(Name("GENRL", 52), Lookup({{0, 0}}), Name("CH", 16),
              Lookup({{0, 0}}));
  std::vector<std::string> logged;
  CAudioOverrides o(k, std::make_unique<CTrackCache>(
                           s.m_Root / "cache", 1u << 20,
                           [&](const std::string &l) { logged.push_back(l); }));
  const CPcm *pSnd = o.Sound(idx.get(), 0, 1);
  REQUIRE(pSnd);
  CHECK(pSnd->m_nChannels == 1);
  CHECK(pSnd->Frames() == 64);
  CHECK(o.Sound(idx.get(), 0, 1) == pSnd); // decoded once
  CHECK(o.Sound(idx.get(), 0, 0) == nullptr);

  CHECK_FALSE(o.Track(idx.get(), 0)); // queued
  o.Cache()->WaitIdle();
  auto t = o.Track(idx.get(), 0);
  REQUIRE(t);
  CHECK(t->extension() == ".wav");
  CHECK(std::filesystem::file_size(*t) == wav.size());
  REQUIRE(logged.size() == 1);
  CHECK(logged[0].find("bytes=") != std::string::npos);
}

TEST_CASE("audio: Ogg Vorbis decodes (tests/host/data/audio/tone.ogg: 0.5 s, "
          "16 kHz mono, made with oggenc)") {
  std::string err;
  auto pcm = DecodeAudioFile(GTASAMF_TEST_DATA_DIR "/audio/tone.ogg", &err);
  REQUIRE_MESSAGE(pcm, err);
  CHECK(pcm->m_nChannels == 1);
  CHECK(pcm->m_nRate == 16000);
  CHECK(pcm->Frames() == 8000);
}

TEST_CASE("audio: the loop given to the game") {
  CPcm p = Tone(1, 22050, 100);
  CHECK(CAudioOverrides::LoopStart(p, -1) == -1);
  CHECK(CAudioOverrides::LoopStart(p, 500) == 0);
  p.m_nLoopStart = 40;
  CHECK(CAudioOverrides::LoopStart(p, -1) == 40);
  p.m_nLoopStart = 100; // past the end
  CHECK(CAudioOverrides::LoopStart(p, 7) == 0);
}
