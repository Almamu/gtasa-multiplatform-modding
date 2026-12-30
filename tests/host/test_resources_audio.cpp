// 008 T029-T031: decoding packs' audio, the game's lookup files, the track cache.
#include "doctest.h"

#include <cstring>
#include <fstream>

#include "common/resources/audio_decode.h"
#include "common/resources/audio_overrides.h"
#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "resources_fixture.h"

using namespace gtasamf::resources;
using resources_test::Scratch;

namespace {

Pcm tone(int channels, std::uint32_t rate, std::size_t frames)
{
    Pcm p;
    p.rate = rate;
    p.channels = channels;
    for (std::size_t i = 0; i < frames * std::size_t(channels); ++i) p.samples.push_back(std::int16_t(i * 37));
    return p;
}

void put32(std::vector<std::uint8_t>& b, std::uint32_t v)
{
    for (int i = 0; i < 4; ++i) b.push_back(std::uint8_t(v >> (8 * i)));
}

std::vector<std::uint8_t> name(const char* n, std::size_t stride)
{
    std::vector<std::uint8_t> b(stride, 0);
    std::memcpy(b.data(), n, std::strlen(n));
    return b;
}

std::vector<std::uint8_t> lookup(std::initializer_list<std::pair<int, std::uint32_t>> items)
{
    std::vector<std::uint8_t> b;
    for (auto [pak, off] : items) {
        b.push_back(std::uint8_t(pak));
        b.insert(b.end(), 3, 0);
        put32(b, off);
        put32(b, 100);
    }
    return b;
}

} // namespace

TEST_CASE("audio: WAV round trip, mono and stereo, 8-bit, the smpl loop, refusals")
{
    Pcm st = tone(2, 22050, 100);
    auto bytes = encode_wav(st);
    auto back = decode_audio(bytes, nullptr);
    REQUIRE(back);
    CHECK(back->channels == 2);
    CHECK(back->rate == 22050);
    CHECK(back->samples == st.samples);
    CHECK(to_mono(*back).channels == 1);
    CHECK(to_mono(*back).frames() == 100);
    CHECK(to_stereo(to_mono(*back)).samples.size() == 200);

    // 8-bit mono with a smpl chunk looping at frame 40
    std::vector<std::uint8_t> w = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' '};
    put32(w, 16);
    w.insert(w.end(), {1, 0, 1, 0});
    put32(w, 8000);
    put32(w, 8000);
    w.insert(w.end(), {1, 0, 8, 0});
    w.insert(w.end(), {'s', 'm', 'p', 'l'});
    put32(w, 36 + 24);
    for (int i = 0; i < 7; ++i) put32(w, 0);
    put32(w, 1); // loops
    put32(w, 0);
    put32(w, 0); // cue id
    put32(w, 0); // type
    put32(w, 40); // start
    put32(w, 99);
    put32(w, 0);
    put32(w, 0);
    w.insert(w.end(), {'d', 'a', 't', 'a'});
    put32(w, 4);
    w.insert(w.end(), {128, 255, 0, 128});
    auto m = decode_audio(w, nullptr);
    REQUIRE(m);
    CHECK(m->channels == 1);
    CHECK(m->loop_start == 40);
    REQUIRE(m->samples.size() == 4);
    CHECK(m->samples[0] == 0);
    CHECK(m->samples[2] == -32768);

    std::string err;
    CHECK_FALSE(decode_audio({'n', 'o', 'p', 'e'}, &err));
    CHECK(err == "not a WAV file");
    CHECK_FALSE(decode_audio({'O', 'g', 'g', 'S', 0, 0}, &err));
    CHECK(err == "Ogg Vorbis couldn't be decoded");
}

TEST_CASE("audio: the game's lookup files name sounds and tracks by pak and file order")
{
    std::vector<std::uint8_t> paks = name("GENRL", 52), more = name("SPC_EA", 52);
    paks.insert(paks.end(), more.begin(), more.end());
    // banks 0..3: genrl@200, spc_ea@0, genrl@0, genrl@100 → genrl 3, spc_ea 1, genrl 1, genrl 2
    auto banks = lookup({{0, 200}, {1, 0}, {0, 0}, {0, 100}});
    std::vector<std::uint8_t> strm = name("CH", 16);
    auto tracks = lookup({{0, 500}, {0, 0}});
    AudioKeys k;
    k.load_bytes(paks, banks, strm, tracks);
    CHECK(k.banks() == 4);
    CHECK(k.sound_key(0, 11) == "sfx|genrl|3|12");
    CHECK(k.sound_key(1, 0) == "sfx|spc_ea|1|1");
    CHECK(k.sound_key(3, 4) == "sfx|genrl|2|5");
    CHECK(k.sound_key(9, 0).empty());
    CHECK(k.track_key(0) == "stream|ch|2");
    CHECK(k.track_key(1) == "stream|ch|1");
    CHECK(k.track_key(2).empty());
}

TEST_CASE("audio: a pack's sound and track served; the track cached as WAV")
{
    Scratch s;
    auto wav = encode_wav(tone(2, 32000, 64));
    std::string bytes(wav.begin(), wav.end());
    s.write("packs/p/audio/sfx/GENRL/Bank_001/sound_002.wav", bytes);
    s.write("packs/p/audio/streams/CH/Track_001.wav", bytes);
    auto idx = build_index(discover(s.root / "packs", {}), {{"p", true}});
    REQUIRE(idx->find("sfx|genrl|1|2"));
    AudioKeys k;
    k.load_bytes(name("GENRL", 52), lookup({{0, 0}}), name("CH", 16), lookup({{0, 0}}));
    std::vector<std::string> logged;
    AudioOverrides o(k, std::make_unique<TrackCache>(s.root / "cache", 1u << 20,
                                                     [&](const std::string& l) { logged.push_back(l); }));
    const Pcm* snd = o.sound(idx.get(), 0, 1);
    REQUIRE(snd);
    CHECK(snd->channels == 1);
    CHECK(snd->frames() == 64);
    CHECK(o.sound(idx.get(), 0, 1) == snd); // decoded once
    CHECK(o.sound(idx.get(), 0, 0) == nullptr);

    CHECK_FALSE(o.track(idx.get(), 0)); // queued
    o.cache()->wait_idle();
    auto t = o.track(idx.get(), 0);
    REQUIRE(t);
    CHECK(t->extension() == ".wav");
    CHECK(std::filesystem::file_size(*t) == wav.size());
    REQUIRE(logged.size() == 1);
    CHECK(logged[0].find("bytes=") != std::string::npos);
}

TEST_CASE("audio: Ogg Vorbis decodes (tests/host/data/audio/tone.ogg: 0.5 s, 16 kHz mono, made with oggenc)")
{
    std::string err;
    auto pcm = decode_audio_file(GTASAMF_TEST_DATA_DIR "/audio/tone.ogg", &err);
    REQUIRE_MESSAGE(pcm, err);
    CHECK(pcm->channels == 1);
    CHECK(pcm->rate == 16000);
    CHECK(pcm->frames() == 8000);
}

TEST_CASE("audio: the loop given to the game")
{
    Pcm p = tone(1, 22050, 100);
    CHECK(AudioOverrides::loop_start(p, -1) == -1);
    CHECK(AudioOverrides::loop_start(p, 500) == 0);
    p.loop_start = 40;
    CHECK(AudioOverrides::loop_start(p, -1) == 40);
    p.loop_start = 100; // past the end
    CHECK(AudioOverrides::loop_start(p, 7) == 0);
}
