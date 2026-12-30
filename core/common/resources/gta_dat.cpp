// Spec 009: the generated gta.dat (research R5).
#include "common/resources/gta_dat.h"

#include <cctype>

namespace gtasamf::resources {

std::string CGtaDat::LineTag(std::string_view line) {
  while (!line.empty() && (line.front() == ' ' || line.front() == '\t'))
    line.remove_prefix(1);
  if (line.size() < 4 || (line[3] != ' ' && line[3] != '\t'))
    return {};
  std::string tag(line.substr(0, 3));
  for (char &c : tag)
    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
  return tag == "IDE" || tag == "IPL" ? tag : std::string();
}

std::string CGtaDat::Generate(std::string_view base,
                              const std::vector<std::string> &ide,
                              const std::vector<std::string> &ipl) {
  const bool crlf = base.find("\r\n") != std::string_view::npos;
  const std::string eol = crlf ? "\r\n" : "\n";
  std::vector<std::string_view> lines;
  for (size_t start = 0; start < base.size();) {
    size_t end = base.find('\n', start);
    if (end == std::string_view::npos)
      end = base.size();
    std::string_view l = base.substr(start, end - start);
    if (!l.empty() && l.back() == '\r')
      l.remove_suffix(1);
    lines.push_back(l);
    start = end + 1;
  }
  // after the last IDE line (before the first IPL line, where the game reads
  // its archives' directories) and after the last IPL line
  size_t lastIde = lines.size(), lastIpl = lines.size();
  for (size_t i = 0; i < lines.size(); ++i) {
    const std::string tag = LineTag(lines[i]);
    if (tag == "IDE")
      lastIde = i;
    if (tag == "IPL")
      lastIpl = i;
  }
  auto emit = [&](std::string &out, const char *pTag,
                  const std::vector<std::string> &names) {
    for (const std::string &n : names)
      out += std::string(pTag) + " DATA\\GTASAMF\\" + n + eol;
  };
  std::string out;
  bool ideDone = false, iplDone = false;
  for (size_t i = 0; i < lines.size(); ++i) {
    if (!ideDone && lastIde == lines.size() && LineTag(lines[i]) == "IPL") {
      emit(out, "IDE", ide); // no IDE line: before the first IPL line
      ideDone = true;
    }
    out += std::string(lines[i]) + eol;
    if (i == lastIde) {
      emit(out, "IDE", ide);
      ideDone = true;
    }
    if (i == lastIpl) {
      emit(out, "IPL", ipl);
      iplDone = true;
    }
  }
  if (!ideDone)
    emit(out, "IDE", ide);
  if (!iplDone)
    emit(out, "IPL", ipl);
  return out;
}

std::set<std::string> CGtaDat::NamedFiles(std::string_view text) {
  std::set<std::string> names;
  for (size_t start = 0; start < text.size();) {
    size_t end = text.find('\n', start);
    if (end == std::string_view::npos)
      end = text.size();
    std::string_view l = text.substr(start, end - start);
    start = end + 1;
    if (LineTag(l).empty())
      continue;
    while (!l.empty() && (l.back() == '\r' || l.back() == ' ' ||
                          l.back() == '\t'))
      l.remove_suffix(1);
    const size_t slash = l.find_last_of("\\/ \t");
    std::string name(slash == std::string_view::npos ? l : l.substr(slash + 1));
    for (char &c : name)
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    names.insert(name);
  }
  return names;
}

} // namespace gtasamf::resources
