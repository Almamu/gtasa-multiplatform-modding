#include "common/modding_file.h"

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

// A 0x-prefixed RVA or image base.
bool ParseRva(std::string_view s, uint64_t &out) {
  return s.size() > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X') &&
         ParseHex(s.substr(2), 16, out);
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

// Only spaces and tabs left.
bool AtEnd(std::string_view line, size_t pos) {
  for (; pos < line.size(); ++pos)
    if (line[pos] != ' ' && line[pos] != '\t')
      return false;
  return true;
}

// A value at pos: a quoted string (unescaped into out, with exactly the v1
// spec's escapes) or a bare word (to the next space, tab or the end). Advances
// pos past the value; after a closing quote only a space, tab or the end may
// follow. On failure, pErr says why.
bool ReadValue(std::string_view line, size_t &pos, std::string &out,
               const char *&pErr) {
  if (pos >= line.size()) {
    pErr = "missing value";
    return false;
  }
  if (line[pos] != '"') {
    size_t start = pos;
    while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t')
      ++pos;
    out = std::string(line.substr(start, pos - start));
    return true;
  }
  ++pos;
  out.clear();
  for (;;) {
    if (pos >= line.size()) {
      pErr = "unterminated string";
      return false;
    }
    char c = line[pos++];
    if (c == '"') {
      if (pos < line.size() && line[pos] != ' ' && line[pos] != '\t') {
        pErr = "bytes after a string";
        return false;
      }
      return true;
    }
    if (c == '\\') {
      if (pos >= line.size()) {
        pErr = "unterminated escape";
        return false;
      }
      switch (line[pos++]) {
      case '\\':
        out += '\\';
        break;
      case '"':
        out += '"';
        break;
      case 'n':
        out += '\n';
        break;
      case 't':
        out += '\t';
        break;
      default:
        pErr = "bad escape";
        return false;
      }
    } else {
      unsigned char u = static_cast<unsigned char>(c);
      if (u < 0x20 || u == 0x7f) {
        pErr = "control character in a string";
        return false;
      }
      out += c;
    }
  }
}

// The consumed value of a setting line: ReadValue plus nothing but spaces
// after it.
bool ReadSettingValue(std::string_view text, std::string &out,
                      const char *&pErr) {
  size_t pos = 0;
  if (!ReadValue(text, pos, out, pErr))
    return false;
  if (!AtEnd(text, pos)) {
    pErr = "bytes after a value";
    return false;
  }
  return true;
}

CParseError BadKey(uint32_t n, const std::string &what) {
  return {PARSE_ERROR_BAD_BUILD_LINE, n, what};
}

CParseError BadLine(uint32_t n, const char *pWhat) {
  return {PARSE_ERROR_BAD_LINE, n, pWhat};
}

} // namespace

std::variant<CModdingManifest, CParseError>
ParseModdingFile(std::string_view bytes) {
  if (bytes.size() > SYMBOLS_FILE_MAX_BYTES)
    return CParseError{PARSE_ERROR_TOO_LARGE, 0, "larger than 16 MiB"};
  if (bytes.substr(0, 3) == "\xEF\xBB\xBF")
    bytes.remove_prefix(3);

  enum eSection {
    SECTION_NONE,
    SECTION_MANIFEST,
    SECTION_ABI,
    SECTION_SYMBOLS,
    SECTION_OTHER // skipped without validation
  };
  eSection section = SECTION_NONE;

  CModdingManifest m;
  bool haveFormat = false, haveBuildId = false, haveBase = false,
       haveReloc = false, haveGenerator = false, haveTriple = false,
       haveRevision = false;

  size_t pos = 0;
  uint32_t n = 0;
  while (pos < bytes.size()) {
    std::string_view line = NextLine(bytes, pos);
    ++n;
    if (IsBlank(line) || line.front() == '#')
      continue;

    if (line.front() == '[') {
      size_t close = line.find(']');
      if (close == std::string_view::npos)
        return BadLine(n, "section line has no ]");
      if (!AtEnd(line, close + 1))
        return BadLine(n, "bytes after a section line");
      std::string_view name = line.substr(1, close - 1);
      if (name.empty() || name.size() > 64)
        return BadLine(n, "bad section name");
      if (name == "manifest")
        section = SECTION_MANIFEST;
      else if (name == "abi")
        section = SECTION_ABI;
      else if (name == "symbols")
        section = SECTION_SYMBOLS;
      else
        section = SECTION_OTHER;
      continue;
    }

    if (section == SECTION_OTHER)
      continue; // layout and unknown sections: skipped without validation
    if (section == SECTION_NONE)
      return BadLine(n, "line outside a section");

    if (section == SECTION_SYMBOLS) {
      // symbol 1*SP attr=value { 1*SP attr=value }; rva, name and key are
      // read, every other attribute is accepted and ignored, and the first
      // rva/name/key wins
      if (line.substr(0, 6) != "symbol")
        return BadLine(n, "line in [symbols] isn't a symbol record");
      size_t p = 6;
      if (p >= line.size() || (line[p] != ' ' && line[p] != '\t'))
        return BadLine(n, "symbol record has no attributes");
      CModdingSymbol s;
      s.m_nLine = n;
      bool haveRva = false, haveName = false, haveKey = false;
      for (;;) {
        while (p < line.size() && (line[p] == ' ' || line[p] == '\t'))
          ++p;
        if (p >= line.size())
          break;
        size_t keyStart = p;
        while (p < line.size() && line[p] != '=' && line[p] != ' ' &&
               line[p] != '\t')
          ++p;
        std::string_view attr = line.substr(keyStart, p - keyStart);
        if (attr.empty())
          return BadLine(n, "attribute without a key");
        if (p >= line.size() || line[p] != '=')
          return BadLine(n, "attribute without =");
        ++p;
        std::string value;
        const char *pErr = nullptr;
        if (!ReadValue(line, p, value, pErr))
          return BadLine(n, pErr);
        if (attr == "rva" && !haveRva) {
          haveRva = true;
          if (!ParseRva(value, s.m_nRva))
            return BadLine(n, "rva isn't 0x hexadecimal");
        } else if (attr == "name" && !haveName) {
          haveName = true;
          if (value.empty() || value.size() > SYMBOL_NAME_MAX_BYTES)
            return BadLine(n, "name empty or longer than 1024 bytes");
          s.m_Name = std::move(value);
        } else if (attr == "key" && !haveKey) {
          haveKey = true;
          if (value.empty() || value.size() > SYMBOL_NAME_MAX_BYTES)
            return BadLine(n, "key empty or longer than 1024 bytes");
          s.m_Key = std::move(value);
        }
      }
      if (!haveRva)
        return BadLine(n, "symbol record without rva");
      if (!haveName)
        return BadLine(n, "symbol record without name");
      m.m_Symbols.push_back(std::move(s));
      continue;
    }

    // [manifest] or [abi]: a setting line, key=value. Consumed keys are
    // validated; unknown keys are ignored whole.
    size_t eq = line.find('=');
    if (eq == std::string_view::npos || eq == 0)
      return BadLine(n, "setting line isn't \"<key>=<value>\"");
    std::string_view key = line.substr(0, eq);
    if (key.find(' ') != std::string_view::npos ||
        key.find('\t') != std::string_view::npos)
      return BadLine(n, "setting key has a space");
    std::string_view text = line.substr(eq + 1);

    std::string value;
    const char *pErr = nullptr;
    if (section == SECTION_MANIFEST) {
      if (key == "format_version") {
        if (haveFormat)
          return BadKey(n, "[manifest] format_version given twice");
        haveFormat = true;
        if (!ReadSettingValue(text, value, pErr))
          return BadKey(n, pErr);
        if (value != "1")
          return BadKey(n, "unsupported format_version (not 1)");
      } else if (key == "build_id") {
        if (haveBuildId)
          return BadKey(n, "[manifest] build_id given twice");
        haveBuildId = true;
        if (!ReadSettingValue(text, value, pErr))
          return BadKey(n, pErr);
        if (!ParseSha256(value, m.m_BuildId))
          return BadKey(n, "[manifest] build_id isn't 64 hexadecimal digits");
      } else if (key == "generator" || key == "target_triple" ||
                 key == "source_revision") {
        bool &seen = key == "generator"       ? haveGenerator
                     : key == "target_triple" ? haveTriple
                                              : haveRevision;
        if (seen)
          return BadKey(n, "[manifest] " + std::string(key) + " given twice");
        seen = true;
        if (!ReadSettingValue(text, value, pErr))
          return BadKey(n, pErr);
        if (key == "generator")
          m.m_Generator = std::move(value);
        else if (key == "target_triple")
          m.m_TargetTriple = std::move(value);
        else
          m.m_SourceRevision = std::move(value);
      }
    } else { // SECTION_ABI
      if (key == "image_base") {
        if (haveBase)
          return BadKey(n, "[abi] image_base given twice");
        haveBase = true;
        if (!ReadSettingValue(text, value, pErr))
          return BadKey(n, pErr);
        if (!ParseRva(value, m.m_nImageBase))
          return BadKey(n, "[abi] image_base isn't 0x hexadecimal");
      } else if (key == "relocatable") {
        if (haveReloc)
          return BadKey(n, "[abi] relocatable given twice");
        haveReloc = true;
        if (!ReadSettingValue(text, value, pErr))
          return BadKey(n, pErr);
        if (value == "true")
          m.m_bRelocatable = true;
        else if (value == "false")
          m.m_bRelocatable = false;
        else
          return BadKey(n, "[abi] relocatable isn't true or false");
      }
    }
  }

  if (!haveFormat)
    return CParseError{PARSE_ERROR_NO_BUILD_LINE, 0,
                       "no [manifest] format_version"};
  if (!haveBuildId)
    return CParseError{PARSE_ERROR_NO_BUILD_LINE, 0, "no [manifest] build_id"};
  if (!haveBase)
    return CParseError{PARSE_ERROR_NO_BUILD_LINE, 0, "no [abi] image_base"};
  if (!haveReloc)
    return CParseError{PARSE_ERROR_NO_BUILD_LINE, 0, "no [abi] relocatable"};
  if (m.m_Symbols.empty())
    return CParseError{PARSE_ERROR_NO_SYMBOLS, 0, "no symbols"};
  return m;
}

} // namespace gtasamf
