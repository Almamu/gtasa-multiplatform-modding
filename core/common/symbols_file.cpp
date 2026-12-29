#include "common/symbols_file.h"

#include <array>

namespace gtasamf {
namespace {

int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// 1..max_digits hex digits, nothing else.
bool parse_hex(std::string_view s, std::size_t max_digits, std::uint64_t& out)
{
    if (s.empty() || s.size() > max_digits) return false;
    std::uint64_t v = 0;
    for (char c : s) {
        int d = hex_value(c);
        if (d < 0) return false;
        v = (v << 4) | static_cast<std::uint64_t>(d);
    }
    out = v;
    return true;
}

bool parse_sha256(std::string_view s, Sha256Digest& out)
{
    if (s.size() != 64) return false;
    for (std::size_t i = 0; i < 32; ++i) {
        int hi = hex_value(s[2 * i]), lo = hex_value(s[2 * i + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = static_cast<std::uint8_t>((hi << 4) | lo);
    }
    return true;
}

// name-byte: not SP, HTAB, CR, LF, a byte < 0x20, or 0x7F
bool is_name_byte(char c)
{
    unsigned char u = static_cast<unsigned char>(c);
    return u > 0x20 && u != 0x7f;
}

bool is_blank(std::string_view line)
{
    for (char c : line)
        if (c != ' ' && c != '\t' && c != '\r') return false;
    return true;
}

// The next physical line (without LF, and without one CR before it), advancing pos.
std::string_view next_line(std::string_view bytes, std::size_t& pos)
{
    std::size_t end = bytes.find('\n', pos);
    std::string_view line =
        bytes.substr(pos, end == std::string_view::npos ? std::string_view::npos : end - pos);
    pos = end == std::string_view::npos ? bytes.size() : end + 1;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    return line;
}

ParseError bad_build(std::uint32_t line, std::string what)
{
    return {ParseErrorKind::BadBuildLine, line, "build line: " + what};
}

// "# <exe> <arch> <format>, base 0x<hex>, fixed|relocatable, sha256 <64 hex>{, <key> <value>}"
std::variant<BuildLine, ParseError> parse_build_line(std::string_view line, std::uint32_t n)
{
    if (line.substr(0, 2) != "# ") return bad_build(n, "doesn't start with \"# \"");
    BuildLine b;
    b.raw = line.substr(2);

    // split on ", "
    std::array<std::string_view, 64> fields{};
    std::size_t count = 0;
    for (std::string_view rest = b.raw;;) {
        if (count == fields.size()) return bad_build(n, "too many fields");
        std::size_t comma = rest.find(", ");
        fields[count++] = rest.substr(0, comma);
        if (comma == std::string_view::npos) break;
        rest.remove_prefix(comma + 2);
    }
    if (count < 4) return bad_build(n, "needs the build, base, placement and sha256");

    // field 0: "<exe> <arch> <format>"; the exe's name may hold spaces, so split from the right
    std::string_view who = fields[0];
    std::size_t s2 = who.rfind(' ');
    std::size_t s1 = s2 == std::string_view::npos || s2 == 0 ? std::string_view::npos
                                                             : who.rfind(' ', s2 - 1);
    if (s1 == std::string_view::npos || s1 == 0 || s2 == s1 + 1 || s2 + 1 == who.size())
        return bad_build(n, "first field isn't \"<exe> <arch> <format>\"");
    b.exe = who.substr(0, s1);
    b.arch = who.substr(s1 + 1, s2 - s1 - 1);
    b.format = who.substr(s2 + 1);

    std::string_view base = fields[1];
    if (base.substr(0, 7) != "base 0x" || !parse_hex(base.substr(7), 16, b.base))
        return bad_build(n, "no \"base 0x<hex>\"");

    if (fields[2] == "fixed")
        b.placement = Placement::Fixed;
    else if (fields[2] == "relocatable")
        b.placement = Placement::Relocatable;
    else
        return bad_build(n, "placement isn't fixed or relocatable");

    std::string_view sha = fields[3];
    if (sha.substr(0, 7) != "sha256 " || !parse_sha256(sha.substr(7), b.sha256))
        return bad_build(n, "no \"sha256 <64 hex digits>\"");

    // further "<key> <value>" fields: revision is recorded, others are ignored, none repeats
    std::array<std::string_view, 64> keys{};
    std::size_t nkeys = 0;
    keys[nkeys++] = "base";
    keys[nkeys++] = "sha256";
    for (std::size_t i = 4; i < count; ++i) {
        std::string_view f = fields[i];
        std::size_t sp = f.find(' ');
        if (sp == std::string_view::npos || sp == 0 || sp + 1 == f.size())
            return bad_build(n, "field isn't \"<key> <value>\"");
        std::string_view key = f.substr(0, sp), value = f.substr(sp + 1);
        if (value.find(' ') != std::string_view::npos || value.find(',') != std::string_view::npos)
            return bad_build(n, "field \"" + std::string(key) + "\" has a space or comma in its value");
        for (std::size_t k = 0; k < nkeys; ++k)
            if (keys[k] == key) return bad_build(n, "field \"" + std::string(key) + "\" given twice");
        keys[nkeys++] = key;
        if (key == "revision") b.revision = value;
    }
    return b;
}

ParseError bad_line(std::uint32_t n, const char* what)
{
    return {ParseErrorKind::BadLine, n, what};
}

} // namespace

std::variant<SymbolsFile, ParseError> parse_symbols_file(std::string_view bytes)
{
    if (bytes.size() > kSymbolsFileMaxBytes)
        return ParseError{ParseErrorKind::TooLarge, 0, "larger than 16 MiB"};
    if (bytes.substr(0, 3) == "\xEF\xBB\xBF") bytes.remove_prefix(3);

    SymbolsFile file;
    std::size_t pos = 0;
    std::uint32_t n = 0;

    // the first non-empty line is the build line
    bool have_build = false;
    while (pos < bytes.size()) {
        std::string_view line = next_line(bytes, pos);
        ++n;
        if (is_blank(line)) continue;
        auto b = parse_build_line(line, n);
        if (auto* e = std::get_if<ParseError>(&b)) return *e;
        file.build = std::get<BuildLine>(b);
        have_build = true;
        break;
    }
    if (!have_build) return ParseError{ParseErrorKind::NoBuildLine, 0, "no build line"};

    while (pos < bytes.size()) {
        std::string_view line = next_line(bytes, pos);
        ++n;
        if (is_blank(line) || line.front() == '#') continue;

        // address SP name { HTAB field }; a field `key:<key>` is the symbol's key, the others (the readable
        // form) are ignored
        std::size_t sp = line.find(' ');
        if (sp == std::string_view::npos) return bad_line(n, "symbol line isn't \"<address> <name>\"");
        ParsedSymbol s;
        if (!parse_hex(line.substr(0, sp), 16, s.address))
            return bad_line(n, "address isn't 1 to 16 hex digits");
        std::string_view rest = line.substr(sp + 1);
        std::size_t tab = rest.find('\t');
        std::string_view name = rest.substr(0, tab);
        if (name.empty()) return bad_line(n, "no name");
        if (name.size() > kSymbolNameMaxBytes) return bad_line(n, "name longer than 1024 bytes");
        for (char c : name)
            if (!is_name_byte(c)) return bad_line(n, "name has a space or control byte");
        while (tab != std::string_view::npos) {
            std::size_t next = rest.find('\t', tab + 1);
            std::string_view field = rest.substr(tab + 1, next == std::string_view::npos ? std::string_view::npos : next - tab - 1);
            if (field.substr(0, 4) == "key:") {
                std::string_view key = field.substr(4);
                while (!key.empty() && (key.back() == '\r' || key.back() == ' ')) key.remove_suffix(1);
                if (key.empty() || key.size() > kSymbolNameMaxBytes) return bad_line(n, "key empty or longer than 1024 bytes");
                s.key = key;
            }
            tab = next;
        }
        s.name = name;
        s.line = n;
        file.symbols.push_back(s);
    }
    if (file.symbols.empty()) return ParseError{ParseErrorKind::NoSymbols, 0, "no symbols"};
    return file;
}

} // namespace gtasamf
