// Spec 008 on sa_modern (contracts/embed-resources.md): the host's table and the core entries.
#include "common/resources/embed_resource_backend.h"
#include "common/resources/path_text.h"

#include <cctype>
#include <cstring>
#include <string>

namespace gtasamf::resources::embed {
namespace fs = std::filesystem;
namespace {

gtasamf_embed_resources g_table;
bool g_have = false;

bool archives_complete(const gtasamf_embed_resources& t)
{
    return t.archive_count && t.archive_name && t.archive_handle && t.slot_count && t.slot_get && t.slot_set &&
           t.slot_set_next_on_cd && t.buffer_sectors && t.buffer_grow && t.slot_for_name;
}

std::string lower(std::string s)
{
    for (char& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

class EmbedStreaming final : public StreamingAccess {
public:
    int archive_count() const override { return g_table.archive_count(); }
    std::string archive_name(int image) const override
    {
        const char* n = g_table.archive_name(image);
        return n ? n : "";
    }
    fs::path archive_path(int image) const override
    {
        return resolve_no_case(game_dir().value_or(fs::current_path()), archive_name(image));
    }
    std::uint32_t archive_handle(int image) const override { return g_table.archive_handle(image); }
    int slot_count() const override { return g_table.slot_count(); }
    StreamingSlot slot(int index) const override
    {
        StreamingSlot s;
        gtasamf_i32 image = 0, status = 0, next = -1;
        gtasamf_u32 posn = 0, size = 0;
        g_table.slot_get(index, &image, &posn, &size, &status, &next);
        s.image = image;
        s.posn = posn;
        s.size = size;
        s.status = status;
        s.next_on_cd = next;
        return s;
    }
    void set_slot(int index, int image, std::uint32_t posn, std::uint32_t size) override
    {
        g_table.slot_set(index, image, posn, size);
    }
    void set_next_on_cd(int index, int next) override { g_table.slot_set_next_on_cd(index, next); }
    std::uint32_t buffer_sectors() const override { return g_table.buffer_sectors(); }
    bool grow_buffer(std::uint32_t sectors) override { return g_table.buffer_grow(sectors) != 0; }
    int slot_for_name(std::string_view entry) const override
    {
        const std::string n(entry);
        return g_table.slot_for_name(n.c_str());
    }
    void read_completed(int channel, bool ok) override
    {
        if (g_table.cd_complete) g_table.cd_complete(channel, ok ? 0 : 1);
    }
};
EmbedStreaming g_streaming;

gtasamf_i32 copy_out_impl(const std::string& s, char* out, gtasamf_u32 cap)
{
    if (!out || cap == 0 || s.size() + 1 > cap) return 0;
    std::memcpy(out, s.c_str(), s.size() + 1);
    return 1;
}

} // namespace

std::string utf8_of(const fs::path& p)
{
    return utf8(p);
}

gtasamf_i32 copy_path(const fs::path& p, char* out, gtasamf_u32 cap) { return copy_out_impl(utf8_of(p), out, cap); }

namespace {

} // namespace

void set_table(const gtasamf_embed_resources* table)
{
    std::memset(&g_table, 0, sizeof g_table);
    g_have = table && table->struct_size >= sizeof(gtasamf_u32);
    // an older host's smaller table: its missing members stay NULL
    if (g_have) std::memcpy(&g_table, table, table->struct_size < sizeof g_table ? table->struct_size : sizeof g_table);
}

session::Kinds kinds()
{
    session::Kinds k;
    if (!g_have) {
        k.unavailable = "archives:no-table,loose:no-table,sounds:no-table,tracks:no-table";
        return k;
    }
    std::string why;
    auto off = [&](const char* kind_reason) { why += (why.empty() ? "" : ",") + std::string(kind_reason); };
    k.archives = archives_complete(g_table);
    if (!k.archives) off("archives:not-in-table");
    k.loose = (g_table.calls & GTASAMF_EMBED_RES_LOOSE) != 0;
    if (!k.loose) off("loose:not-called");
    k.sounds = (g_table.calls & GTASAMF_EMBED_RES_SOUNDS) != 0;
    if (!k.sounds) off("sounds:not-called");
    k.tracks = (g_table.calls & GTASAMF_EMBED_RES_TRACKS) != 0;
    if (!k.tracks) off("tracks:not-called");
    k.tracks_as_wav = k.tracks && (g_table.calls & GTASAMF_EMBED_RES_TRACKS_WAV) != 0;
    k.tracks_ogg_only = k.tracks && !k.tracks_as_wav; // the pack's file as is: the build's Vorbis decoder
    k.ide = k.archives && g_table.load_ide != nullptr;
    if (k.ide)
        k.load_ide = [](const fs::path& file) {
            g_table.load_ide(utf8_of(file).c_str());
            return true;
        };
    else
        off(k.archives ? "ide:not-in-table" : "ide:needs-archives");
    k.unavailable = why;
    return k;
}

StreamingAccess* streaming() { return g_have && archives_complete(g_table) ? &g_streaming : nullptr; }

std::optional<fs::path> game_dir()
{
    if (!g_have || !g_table.game_dir || !*g_table.game_dir) return std::nullopt;
    const char* d = g_table.game_dir;
    return fs::path(std::u8string(reinterpret_cast<const char8_t*>(d), reinterpret_cast<const char8_t*>(d) + std::strlen(d)));
}

fs::path resolve_no_case(const fs::path& root, const std::string& relative)
{
    std::string rel = relative;
    for (char& c : rel)
        if (c == '\\') c = '/';
    fs::path at = root;
    std::size_t start = 0;
    while (start <= rel.size()) {
        std::size_t slash = rel.find('/', start);
        if (slash == std::string::npos) slash = rel.size();
        const std::string part = rel.substr(start, slash - start);
        start = slash + 1;
        if (part.empty()) {
            if (slash == rel.size()) break;
            continue;
        }
        std::error_code ec;
        fs::path next = at / part;
        if (!fs::exists(next, ec)) {
            const std::string want = lower(part);
            for (fs::directory_iterator it(at, ec), end; !ec && it != end; it.increment(ec))
                if (lower(utf8(it->path().filename())) == want) {
                    next = it->path();
                    break;
                }
        }
        at = next;
        if (slash == rel.size()) break;
    }
    return at;
}

} // namespace gtasamf::resources::embed

// --- the core entries (include/gtasamf/embed.h, spec 008) ------------------------------------------

namespace rs = gtasamf::resources::session;

extern "C" void GTASAMF_CDECL gtasamf_embed_cd_directory_loaded(gtasamf_i32 image) { rs::directory_loaded(image); }

extern "C" void GTASAMF_CDECL gtasamf_embed_cd_directories_begin(void) { rs::directories_begin(); }

extern "C" void GTASAMF_CDECL gtasamf_embed_cd_directories_done(void) { rs::directories_done(); }

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_read(gtasamf_i32 channel, void* buffer, gtasamf_u32 posn,
                                                          gtasamf_u32 sectors)
{
    gtasamf::resources::StreamingOverrides* o = rs::streaming();
    return o && buffer && o->read(channel, buffer, posn, sectors) ? 1 : 0;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_status(gtasamf_i32 channel, gtasamf_i32* result)
{
    gtasamf::resources::StreamingOverrides* o = rs::streaming();
    if (!o || !result) return 0;
    std::optional<int> s = o->status(channel);
    if (!s) return 0;
    *result = *s;
    return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_sync(gtasamf_i32 channel, gtasamf_i32* result)
{
    gtasamf::resources::StreamingOverrides* o = rs::streaming();
    if (!o || !result) return 0;
    std::optional<int> s = o->sync(channel);
    if (!s) return 0;
    *result = *s;
    return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_cd_busy(gtasamf_i32 channel)
{
    gtasamf::resources::StreamingOverrides* o = rs::streaming();
    if (!o) return -1;
    std::optional<bool> b = o->busy(channel);
    return b ? (*b ? 1 : 0) : -1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_request_file_size(gtasamf_u32 posn, gtasamf_i32 image,
                                                                    gtasamf_i32* size)
{
    gtasamf::resources::StreamingOverrides* o = rs::streaming();
    if (!o || !size) return 0;
    std::optional<std::uint32_t> s = o->request_file_size(posn, image);
    if (!s) return 0;
    *size = static_cast<gtasamf_i32>(*s);
    return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_open_path(const char* path, const char* mode, char* out,
                                                            gtasamf_u32 cap)
{
    if (!path || !mode || !rs::started() || !rs::kinds().loose) return 0;
    std::optional<std::filesystem::path> p = rs::open_path(path, mode);
    return p ? gtasamf::resources::embed::copy_path(*p, out, cap) : 0;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_sound(gtasamf_i32 bank, gtasamf_i32 sound, gtasamf_i32 original_loop,
                                                        const gtasamf_i16** pcm, gtasamf_u32* samples,
                                                        gtasamf_u32* rate, gtasamf_i32* loop_start)
{
    gtasamf::resources::AudioOverrides* a = rs::audio();
    if (!a || !pcm || !samples || !rate || !loop_start || !rs::kinds().sounds) return 0;
    const gtasamf::resources::Pcm* p = a->sound(rs::index(), bank, sound);
    if (!p) return 0;
    *pcm = p->samples.data();
    *samples = static_cast<gtasamf_u32>(p->samples.size());
    *rate = p->rate;
    *loop_start = gtasamf::resources::AudioOverrides::loop_start(*p, original_loop);
    return 1;
}

extern "C" gtasamf_i32 GTASAMF_CDECL gtasamf_embed_track(gtasamf_u32 track, char* out, gtasamf_u32 cap)
{
    gtasamf::resources::AudioOverrides* a = rs::audio();
    if (!a || !rs::started()) return 0;
    const rs::Kinds k = rs::kinds();
    if (!k.tracks) return 0;
    std::optional<std::filesystem::path> p;
    if (k.tracks_as_wav) {
        p = a->track(rs::index(), static_cast<int>(track));
    } else {
        p = a->track_source(rs::index(), static_cast<int>(track));
        if (p) { // played as is by the build's Vorbis decoder: Ogg only (a WAV was logged at start)
            std::string ext = gtasamf::resources::utf8(p->extension());
            for (char& c : ext) c = char(std::tolower(static_cast<unsigned char>(c)));
            if (ext != ".ogg") p.reset();
        }
    }
    return p ? gtasamf::resources::embed::copy_path(*p, out, cap) : 0;
}
