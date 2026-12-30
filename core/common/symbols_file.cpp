#include "common/symbols_file.h"

#include <array>

namespace gtasamf {
namespace {

int HexValue(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

// 1..max_digits hex digits, nothing else.
bool ParseHex(std::string_view s, size_t maxDigits, uint64_t &out) {
  if (s.empty() || s.size() > maxDigits)
    return false;
  uint64_t v = 0;
  for (char c : s) {
    int d = HexValue(c);
    if (d < 0)
      return false;
    v = (v << 4) | static_cast<uint64_t>(d);
  }
  out = v;
  return true;
}

bool ParseSha256(std::string_view s, Sha256Digest &out) {
  if (s.size() != 64)
    return false;
  for (size_t i = 0; i < 32; ++i) {
    int hi = HexValue(s[2 * i]), lo = HexValue(s[2 * i + 1]);
    if (hi < 0 || lo < 0)
      return false;
    out[i] = static_cast<uint8_t>((hi << 4) | lo);
  }
  return true;
}

// name-byte: not SP, HTAB, CR, LF, a byte < 0x20, or 0x7F
bool IsNameByte(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return u > 0x20 && u != 0x7f;
}

bool IsBlank(std::string_view line) {
  for (char c : line)
    if (c != ' ' && c != '\t' && c != '\r')
      return false;
  return true;
}

// The next physical line (without LF, and without one CR before it), advancing
// pos.
std::string_view NextLine(std::string_view bytes, size_t &pos) {
  size_t end = bytes.find('\n', pos);
  std::string_view line = bytes.substr(
      pos, end == std::string_view::npos ? std::string_view::npos : end - pos);
  pos = end == std::string_view::npos ? bytes.size() : end + 1;
  if (!line.empty() && line.back() == '\r')
    line.remove_suffix(1);
  return line;
}

CParseError BadBuild(uint32_t line, const std::string &what) {
  return {PARSE_ERROR_BAD_BUILD_LINE, line, "build line: " + what};
}

// "# <exe> <arch> <format>, base 0x<hex>, fixed|relocatable, sha256 <64 hex>{,
// <key> <value>}"
std::variant<CBuildLine, CParseError> ParseBuildLine(std::string_view line,
                                                     uint32_t n) {
  if (line.substr(0, 2) != "# ")
    return BadBuild(n, "doesn't start with \"# \"");
  CBuildLine b;
  b.m_Raw = line.substr(2);

  // split on ", "
  std::array<std::string_view, 64> fields{};
  size_t count = 0;
  for (std::string_view rest = b.m_Raw;;) {
    if (count == fields.size())
      return BadBuild(n, "too many fields");
    size_t comma = rest.find(", ");
    fields[count++] = rest.substr(0, comma);
    if (comma == std::string_view::npos)
      break;
    rest.remove_prefix(comma + 2);
  }
  if (count < 4)
    return BadBuild(n, "needs the build, base, placement and sha256");

  // field 0: "<exe> <arch> <format>"; the exe's name may hold spaces, so split
  // from the right
  std::string_view who = fields[0];
  size_t s2 = who.rfind(' ');
  size_t s1 = s2 == std::string_view::npos || s2 == 0 ? std::string_view::npos
                                                      : who.rfind(' ', s2 - 1);
  if (s1 == std::string_view::npos || s1 == 0 || s2 == s1 + 1 ||
      s2 + 1 == who.size())
    return BadBuild(n, "first field isn't \"<exe> <arch> <format>\"");
  b.m_Exe = who.substr(0, s1);
  b.m_Arch = who.substr(s1 + 1, s2 - s1 - 1);
  b.m_Format = who.substr(s2 + 1);

  std::string_view base = fields[1];
  if (base.substr(0, 7) != "base 0x" ||
      !ParseHex(base.substr(7), 16, b.m_nBase))
    return BadBuild(n, "no \"base 0x<hex>\"");

  if (fields[2] == "fixed")
    b.m_Placement = PLACEMENT_FIXED;
  else if (fields[2] == "relocatable")
    b.m_Placement = PLACEMENT_RELOCATABLE;
  else
    return BadBuild(n, "placement isn't fixed or relocatable");

  std::string_view sha = fields[3];
  if (sha.substr(0, 7) != "sha256 " || !ParseSha256(sha.substr(7), b.m_Sha256))
    return BadBuild(n, "no \"sha256 <64 hex digits>\"");

  // further "<key> <value>" fields: revision is recorded, others are ignored,
  // none repeats
  std::array<std::string_view, 64> keys{};
  size_t nkeys = 0;
  keys[nkeys++] = "base";
  keys[nkeys++] = "sha256";
  for (size_t i = 4; i < count; ++i) {
    std::string_view f = fields[i];
    size_t sp = f.find(' ');
    if (sp == std::string_view::npos || sp == 0 || sp + 1 == f.size())
      return BadBuild(n, "field isn't \"<key> <value>\"");
    std::string_view key = f.substr(0, sp), value = f.substr(sp + 1);
    if (value.find(' ') != std::string_view::npos ||
        value.find(',') != std::string_view::npos)
      return BadBuild(n, "field \"" + std::string(key) +
                             "\" has a space or comma in its value");
    for (size_t k = 0; k < nkeys; ++k)
      if (keys[k] == key)
        return BadBuild(n, "field \"" + std::string(key) + "\" given twice");
    keys[nkeys++] = key;
    if (key == "revision")
      b.m_Revision = value;
  }
  return b;
}

CParseError BadLine(uint32_t n, const char *pWhat) {
  return {PARSE_ERROR_BAD_LINE, n, pWhat};
}

} // namespace

std::variant<CSymbolsFile, CParseError>
ParseSymbolsFile(std::string_view bytes) {
  if (bytes.size() > SYMBOLS_FILE_MAX_BYTES)
    return CParseError{PARSE_ERROR_TOO_LARGE, 0, "larger than 16 MiB"};
  if (bytes.substr(0, 3) == "\xEF\xBB\xBF")
    bytes.remove_prefix(3);

  CSymbolsFile file;
  size_t pos = 0;
  uint32_t n = 0;

  // the first non-empty line is the build line
  bool haveBuild = false;
  while (pos < bytes.size()) {
    std::string_view line = NextLine(bytes, pos);
    ++n;
    if (IsBlank(line))
      continue;
    auto b = ParseBuildLine(line, n);
    if (auto *pE = std::get_if<CParseError>(&b))
      return *pE;
    file.m_Build = std::get<CBuildLine>(b);
    haveBuild = true;
    break;
  }
  if (!haveBuild)
    return CParseError{PARSE_ERROR_NO_BUILD_LINE, 0, "no build line"};

  while (pos < bytes.size()) {
    std::string_view line = NextLine(bytes, pos);
    ++n;
    if (IsBlank(line) || line.front() == '#')
      continue;

    // address SP name { HTAB field }; a field `key:<key>` is the symbol's key,
    // the others (the readable form) are ignored
    size_t sp = line.find(' ');
    if (sp == std::string_view::npos)
      return BadLine(n, "symbol line isn't \"<address> <name>\"");
    CParsedSymbol s;
    if (!ParseHex(line.substr(0, sp), 16, s.m_nAddress))
      return BadLine(n, "address isn't 1 to 16 hex digits");
    std::string_view rest = line.substr(sp + 1);
    size_t tab = rest.find('\t');
    std::string_view name = rest.substr(0, tab);
    if (name.empty())
      return BadLine(n, "no name");
    if (name.size() > SYMBOL_NAME_MAX_BYTES)
      return BadLine(n, "name longer than 1024 bytes");
    for (char c : name)
      if (!IsNameByte(c))
        return BadLine(n, "name has a space or control byte");
    while (tab != std::string_view::npos) {
      size_t next = rest.find('\t', tab + 1);
      std::string_view field = rest.substr(
          tab + 1, next == std::string_view::npos ? std::string_view::npos
                                                  : next - tab - 1);
      if (field.substr(0, 4) == "key:") {
        std::string_view key = field.substr(4);
        while (!key.empty() && (key.back() == '\r' || key.back() == ' '))
          key.remove_suffix(1);
        if (key.empty() || key.size() > SYMBOL_NAME_MAX_BYTES)
          return BadLine(n, "key empty or longer than 1024 bytes");
        s.m_Key = key;
      }
      tab = next;
    }
    s.m_Name = name;
    s.m_nLine = n;
    file.m_Symbols.push_back(s);
  }
  if (file.m_Symbols.empty())
    return CParseError{PARSE_ERROR_NO_SYMBOLS, 0, "no symbols"};
  return file;
}

} // namespace gtasamf
