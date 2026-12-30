#include "common/build_catalog.h"

#include <algorithm>

namespace gtasamf {
namespace {

constexpr CCatalogEntry BUILTIN[] = {
#include "build_catalog_data.inc"
};

constexpr std::string_view HEADER =
    "sha256\tplatform\tname\tclassification\tsource\tnotes";

std::vector<std::string_view> Split(std::string_view s, char sep) {
  std::vector<std::string_view> out;
  size_t start = 0;
  for (;;) {
    size_t pos = s.find(sep, start);
    out.push_back(
        s.substr(start, pos == std::string_view::npos ? pos : pos - start));
    if (pos == std::string_view::npos)
      return out;
    start = pos + 1;
  }
}

int HexValue(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  return -1;
}

} // namespace

std::span<const CCatalogEntry> BuiltinCatalog() { return BUILTIN; }

CBuildMatch Classify(const Sha256Digest &sha, ePlatform platform,
                     std::span<const CCatalogEntry> catalog) {
  for (const CCatalogEntry &e : catalog) {
    if (e.m_Platform != platform || e.m_Sha256 != sha)
      continue;
    return {e.m_Classification == CLASSIFICATION_SUPPORTED
                ? CBuildMatch::MATCH_SUPPORTED
                : CBuildMatch::MATCH_UNSUPPORTED,
            &e};
  }
  return {CBuildMatch::MATCH_UNKNOWN, nullptr};
}

const char *ToString(ePlatform platform) {
  switch (platform) {
  case PLATFORM_PC_WIN32_X86:
    return "pc-win32-x86";
  }
  return "unknown";
}

const char *ToString(CBuildMatch::eKind kind) {
  switch (kind) {
  case CBuildMatch::MATCH_SUPPORTED:
    return "supported";
  case CBuildMatch::MATCH_UNSUPPORTED:
    return "unsupported";
  case CBuildMatch::MATCH_UNKNOWN:
    return "unknown";
  }
  return "unknown";
}

CParsedCatalog ParseCatalogTsv(std::string_view text) {
  CParsedCatalog result;
  bool headerSeen = false;
  int lineNo = 0;
  auto fail = [&](const std::string &reason) {
    result.m_bOk = false;
    result.m_Error = "line " + std::to_string(lineNo) + ": " + reason;
    result.m_Entries.clear();
    return result;
  };
  for (std::string_view line : Split(text, '\n')) {
    ++lineNo;
    if (!line.empty() && line.back() == '\r')
      line.remove_suffix(1);
    if (line.empty() || line.front() == '#')
      continue;
    if (!headerSeen) {
      if (line != HEADER)
        return fail("unexpected header");
      headerSeen = true;
      continue;
    }
    std::vector<std::string_view> cols = Split(line, '\t');
    if (cols.size() != 6)
      return fail("expected 6 columns, got " + std::to_string(cols.size()));
    CCatalogEntry entry{};
    if (cols[0].size() != 64)
      return fail("sha256 must be 64 lowercase hex characters");
    for (int i = 0; i < 32; ++i) {
      int hi = HexValue(cols[0][2 * i]), lo = HexValue(cols[0][2 * i + 1]);
      if (hi < 0 || lo < 0)
        return fail("sha256 must be 64 lowercase hex characters");
      entry.m_Sha256[i] = uint8_t(hi * 16 + lo);
    }
    for (const CCatalogEntry &prev : result.m_Entries)
      if (prev.m_Sha256 == entry.m_Sha256)
        return fail("duplicate sha256");
    if (cols[1] != "pc-win32-x86")
      return fail("unknown platform '" + std::string(cols[1]) + "'");
    entry.m_Platform = PLATFORM_PC_WIN32_X86;
    if (cols[2].empty())
      return fail("empty name");
    if (cols[3] == "supported")
      entry.m_Classification = CLASSIFICATION_SUPPORTED;
    else if (cols[3] == "unsupported")
      entry.m_Classification = CLASSIFICATION_UNSUPPORTED;
    else
      return fail("unknown classification '" + std::string(cols[3]) + "'");
    entry.m_pName = result.m_Strings.emplace_back(cols[2]).c_str();
    entry.m_pSource = result.m_Strings.emplace_back(cols[4]).c_str();
    result.m_Entries.push_back(entry);
  }
  if (!headerSeen)
    return fail("missing header");
  result.m_bOk = true;
  return result;
}

} // namespace gtasamf
