#include "common/build_catalog.h"

#include <algorithm>

namespace gtasamf {
namespace {

constexpr CatalogEntry kBuiltin[] = {
#include "build_catalog_data.inc"
};

constexpr std::string_view kHeader = "sha256\tplatform\tname\tclassification\tsource\tnotes";

std::vector<std::string_view> split(std::string_view s, char sep)
{
    std::vector<std::string_view> out;
    std::size_t start = 0;
    for (;;) {
        std::size_t pos = s.find(sep, start);
        out.push_back(s.substr(start, pos == std::string_view::npos ? pos : pos - start));
        if (pos == std::string_view::npos) return out;
        start = pos + 1;
    }
}

int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

} // namespace

std::span<const CatalogEntry> builtin_catalog() { return kBuiltin; }

BuildMatch classify(const Sha256Digest& sha, Platform platform,
                    std::span<const CatalogEntry> catalog)
{
    for (const CatalogEntry& e : catalog) {
        if (e.platform != platform || e.sha256 != sha) continue;
        return {e.classification == Classification::Supported ? BuildMatch::Supported
                                                              : BuildMatch::Unsupported,
                &e};
    }
    return {BuildMatch::Unknown, nullptr};
}

const char* to_string(Platform platform)
{
    switch (platform) {
    case Platform::PcWin32X86: return "pc-win32-x86";
    }
    return "unknown";
}

const char* to_string(BuildMatch::Kind kind)
{
    switch (kind) {
    case BuildMatch::Supported: return "supported";
    case BuildMatch::Unsupported: return "unsupported";
    case BuildMatch::Unknown: return "unknown";
    }
    return "unknown";
}

ParsedCatalog parse_catalog_tsv(std::string_view text)
{
    ParsedCatalog result;
    bool header_seen = false;
    int line_no = 0;
    auto fail = [&](std::string reason) {
        result.ok = false;
        result.error = "line " + std::to_string(line_no) + ": " + reason;
        result.entries.clear();
        return result;
    };
    for (std::string_view line : split(text, '\n')) {
        ++line_no;
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        if (line.empty() || line.front() == '#') continue;
        if (!header_seen) {
            if (line != kHeader) return fail("unexpected header");
            header_seen = true;
            continue;
        }
        std::vector<std::string_view> cols = split(line, '\t');
        if (cols.size() != 6) return fail("expected 6 columns, got " + std::to_string(cols.size()));
        CatalogEntry entry{};
        if (cols[0].size() != 64) return fail("sha256 must be 64 lowercase hex characters");
        for (int i = 0; i < 32; ++i) {
            int hi = hex_value(cols[0][2 * i]), lo = hex_value(cols[0][2 * i + 1]);
            if (hi < 0 || lo < 0) return fail("sha256 must be 64 lowercase hex characters");
            entry.sha256[i] = std::uint8_t(hi * 16 + lo);
        }
        for (const CatalogEntry& prev : result.entries)
            if (prev.sha256 == entry.sha256) return fail("duplicate sha256");
        if (cols[1] != "pc-win32-x86") return fail("unknown platform '" + std::string(cols[1]) + "'");
        entry.platform = Platform::PcWin32X86;
        if (cols[2].empty()) return fail("empty name");
        if (cols[3] == "supported") entry.classification = Classification::Supported;
        else if (cols[3] == "unsupported") entry.classification = Classification::Unsupported;
        else return fail("unknown classification '" + std::string(cols[3]) + "'");
        entry.name = result.strings.emplace_back(cols[2]).c_str();
        entry.source = result.strings.emplace_back(cols[4]).c_str();
        result.entries.push_back(entry);
    }
    if (!header_seen) return fail("missing header");
    result.ok = true;
    return result;
}

} // namespace gtasamf
