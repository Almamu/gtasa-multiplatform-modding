// Spec 009: merging data files as modloader does (research R3).
#include "common/resources/data_merge.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>

namespace gtasamf::resources {

std::string CDataMerge::Normalise(std::string_view fields) {
  // the fields as the game reads them: separated by commas, spaces or tabs;
  // numbers by value; names without regard to case
  std::string out;
  size_t i = 0;
  while (i < fields.size()) {
    while (i < fields.size() && (fields[i] == ',' || fields[i] == ' ' ||
                                 fields[i] == '\t' || fields[i] == '\r'))
      ++i;
    size_t start = i;
    while (i < fields.size() && fields[i] != ',' && fields[i] != ' ' &&
           fields[i] != '\t' && fields[i] != '\r')
      ++i;
    if (start == i)
      break;
    std::string token(fields.substr(start, i - start));
    char *pEnd = nullptr;
    const double number = std::strtod(token.c_str(), &pEnd);
    if (pEnd && *pEnd == '\0' && pEnd != token.c_str()) {
      char buf[32];
      std::snprintf(buf, sizeof buf, "%.9g", number);
      token = buf;
    } else {
      for (char &c : token)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (!out.empty())
      out += ' ';
    out += token;
  }
  return out;
}

CDataParsed CDataMerge::Parse(eDataFormat format, std::string_view text) {
  CDataParsed parsed;
  parsed.m_bCrlf = text.find("\r\n") != std::string_view::npos;
  const bool sectioned =
      format == DATA_FORMAT_IDE || format == DATA_FORMAT_CARCOLS;
  const char comment = sectioned ? '#' : ';';
  std::string section;
  size_t colIndex = 0; // carcols.dat's col section: records by position
  std::vector<std::string_view> rows;
  for (size_t start = 0; start < text.size();) {
    size_t end = text.find('\n', start);
    if (end == std::string_view::npos)
      end = text.size();
    std::string_view row = text.substr(start, end - start);
    if (!row.empty() && row.back() == '\r')
      row.remove_suffix(1);
    rows.push_back(row);
    start = end + 1;
  }
  size_t number = 0;
  for (std::string_view raw : rows) {
    ++number;
    CDataLine line;
    line.m_Text = std::string(raw);
    std::string_view body = raw.substr(0, raw.find(comment));
    const std::string fields = Normalise(body);
    if (!sectioned && fields.empty() && raw.rfind(";the end", 0) == 0)
      line.m_bFileEnd = true;
    if (sectioned && !fields.empty() && fields.find(' ') == std::string::npos) {
      if (fields == "end") {
        line.m_Section = section;
        line.m_bSectionEnd = true;
        section.clear();
      } else if (section.empty()) {
        section = fields; // a section's name: objs, cars, col...
        colIndex = 0;
        line.m_Section = section;
      }
      parsed.m_Lines.push_back(std::move(line));
      continue;
    }
    if (!fields.empty() && (!sectioned || !section.empty())) {
      line.m_Section = section;
      line.m_Value = fields;
      const std::string first = fields.substr(0, fields.find(' '));
      const std::string rest = fields.find(' ') == std::string::npos
                                   ? std::string()
                                   : fields.substr(fields.find(' ') + 1);
      switch (format) {
      case DATA_FORMAT_IDE: {
        if (section == "txdp") {
          line.m_Key = first; // the dictionary
        } else if (section == "2dfx") {
          // (id, position, effect): the first five fields
          size_t cut = 0;
          for (int f = 0; f < 5 && cut != std::string::npos; ++f)
            cut = fields.find(' ', cut + (f ? 1 : 0));
          line.m_Key =
              cut == std::string::npos ? fields : fields.substr(0, cut);
        } else if (section == "objs" || section == "tobj" ||
                   section == "hier" || section == "anim" ||
                   section == "weap" || section == "cars" ||
                   section == "peds") {
          char *pEnd = nullptr;
          std::strtol(first.c_str(), &pEnd, 10);
          if (pEnd && *pEnd == '\0' && !first.empty())
            line.m_Key = first; // the object's id
        } else {
          line.m_Key = fields; // path and others: the line itself
        }
        break;
      }
      case DATA_FORMAT_HANDLING: {
        // cars by their identifier; "! BIKE", "$ PLANE", "% BOAT", "^ 0":
        // the line's type, then the identifier
        if (first == "!" || first == "$" || first == "%" || first == "^") {
          if (!rest.empty())
            line.m_Key = first + " " + rest.substr(0, rest.find(' '));
        } else {
          line.m_Key = first;
        }
        break;
      }
      case DATA_FORMAT_CARCOLS:
        if (section == "col")
          line.m_Key = std::to_string(colIndex++);
        else if (section == "car" || section == "car4")
          line.m_Key = first;
        else
          line.m_Key = fields;
        break;
      case DATA_FORMAT_OBJECT:
        line.m_Key = first;
        break;
      case DATA_FORMAT_OTHER:
        break;
      }
      if (line.m_Key.empty()) {
        parsed.m_Malformed.push_back(number);
        line.m_Value.clear(); // kept as text, not a record
      }
    }
    parsed.m_Lines.push_back(std::move(line));
  }
  return parsed;
}

CDataMergeResult CDataMerge::Merge(eDataFormat format, std::string_view game,
                                   const std::vector<std::string> &copies) {
  CDataMergeResult result;
  const CDataParsed base = Parse(format, game);
  std::vector<CDataParsed> parsed;
  for (const std::string &c : copies) {
    parsed.push_back(Parse(format, c));
    result.m_Malformed.push_back(parsed.back().m_Malformed);
  }
  result.m_Dropped.assign(copies.size(), 0);

  // per record ("section|key"): the game's value, and each copy's (with its
  // line)
  struct CCopyValue {
    size_t m_nCopy;
    const CDataLine *m_pLine;
  };
  std::map<std::string, const CDataLine *> inGame;
  for (const CDataLine &l : base.m_Lines)
    if (!l.m_Key.empty())
      inGame.emplace(l.m_Section + "|" + l.m_Key, &l);
  std::map<std::string, std::vector<CCopyValue>> inCopies;
  for (size_t c = 0; c < parsed.size(); ++c)
    for (const CDataLine &l : parsed[c].m_Lines)
      if (!l.m_Key.empty())
        inCopies[l.m_Section + "|" + l.m_Key].push_back({c, &l});

  // the dominant line for a record, or nullptr: removed (modloader's
  // find_dominant_data with flag_RemoveIfNotExistInOneCustomButInDefault)
  auto dominant = [&](const std::string &id,
                      const CDataLine *pGame) -> const CDataLine * {
    auto it = inCopies.find(id);
    const std::vector<CCopyValue> none;
    const std::vector<CCopyValue> &values =
        it == inCopies.end() ? none : it->second;
    std::set<size_t> has;
    for (const CCopyValue &v : values)
      has.insert(v.m_nCopy);
    if (pGame && has.size() < parsed.size()) { // a copy leaves it out
      for (size_t c = 0; c < parsed.size(); ++c)
        if (!has.count(c))
          ++result.m_Dropped[c];
      return nullptr;
    }
    // the values that differ from the game's, with how many copies have each
    std::map<std::string, size_t> count;
    for (const CCopyValue &v : values)
      if (!pGame || v.m_pLine->m_Value != pGame->m_Value)
        ++count[v.m_pLine->m_Value];
    if (count.empty())
      return pGame;
    const CCopyValue *pBest = nullptr;
    for (const CCopyValue &v : values) { // highest entry first
      if (pGame && v.m_pLine->m_Value == pGame->m_Value)
        continue;
      if (!pBest || count[v.m_pLine->m_Value] < count[pBest->m_pLine->m_Value])
        pBest = &v;
    }
    if (!pBest) // count isn't empty, so a copy has a changed value
      return pGame;
    if (count.size() > 1) {
      CDataConflict conflict;
      conflict.m_Record = (pBest->m_pLine->m_Section.empty()
                               ? std::string()
                               : pBest->m_pLine->m_Section + ":") +
                          pBest->m_pLine->m_Key;
      conflict.m_nWinner = pBest->m_nCopy;
      std::set<std::string> seen{pBest->m_pLine->m_Value};
      for (const CCopyValue &v : values)
        if ((!pGame || v.m_pLine->m_Value != pGame->m_Value) &&
            seen.insert(v.m_pLine->m_Value).second)
          conflict.m_Others.push_back(v.m_nCopy);
      result.m_Conflicts.push_back(std::move(conflict));
    }
    return pBest->m_pLine;
  };

  // records only copies have, per section: lowest entry first, in file order
  std::map<std::string, std::vector<const CDataLine *>> added;
  std::vector<std::string> addedSections; // sections the game's file lacks
  std::set<std::string> gameSections;
  for (const CDataLine &l : base.m_Lines)
    gameSections.insert(l.m_Section);
  std::set<std::string> addedIds;
  for (size_t c = parsed.size(); c-- > 0;)
    for (const CDataLine &l : parsed[c].m_Lines) {
      if (l.m_Key.empty())
        continue;
      const std::string id = l.m_Section + "|" + l.m_Key;
      if (inGame.count(id) || !addedIds.insert(id).second)
        continue;
      if (const CDataLine *pLine = dominant(id, nullptr)) {
        if (!gameSections.count(l.m_Section) && !added.count(l.m_Section))
          addedSections.push_back(l.m_Section);
        added[l.m_Section].push_back(pLine);
      }
    }

  const char *pEol = base.m_bCrlf ? "\r\n" : "\n";
  std::string &out = result.m_Text;
  auto emitAdded = [&](const std::string &section) {
    auto it = added.find(section);
    if (it == added.end())
      return;
    for (const CDataLine *pLine : it->second)
      out += pLine->m_Text + pEol;
    added.erase(it);
  };
  // the game's file in its order: records replaced or removed; the records
  // copies add at the end of their section (before "end", or before ";the
  // end")
  std::map<std::string, size_t> lastEndAt; // the last "end" of each section
  for (size_t i = 0; i < base.m_Lines.size(); ++i)
    if (base.m_Lines[i].m_bSectionEnd)
      lastEndAt[base.m_Lines[i].m_Section] = i;
  for (size_t i = 0; i < base.m_Lines.size(); ++i) {
    const CDataLine &l = base.m_Lines[i];
    if (l.m_bFileEnd) {
      emitAdded("");
      for (const std::string &s : addedSections)
        if (!s.empty()) {
          out += s + pEol;
          emitAdded(s);
          out += std::string("end") + pEol;
        }
      addedSections.clear();
    }
    if (l.m_bSectionEnd) {
      auto at = lastEndAt.find(l.m_Section);
      if (at != lastEndAt.end() && at->second == i)
        emitAdded(l.m_Section);
    }
    if (l.m_Key.empty()) {
      out += l.m_Text + pEol;
      continue;
    }
    if (const CDataLine *pLine = dominant(l.m_Section + "|" + l.m_Key, &l))
      out += pLine->m_Text + pEol;
  }
  emitAdded("");
  for (const std::string &s : addedSections)
    if (!s.empty()) {
      out += s + pEol;
      emitAdded(s);
      out += std::string("end") + pEol;
    }
  return result;
}

} // namespace gtasamf::resources
