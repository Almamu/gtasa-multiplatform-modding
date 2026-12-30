// Shared by the 006 mod tests: a scratch game folder (mods/ and gtasamf/), the
// pre-built test mods of tests/host/mods/, a fake backend and the log lines the
// manager wrote.
#pragma once

#include <filesystem>
#include <random>
#include <string>
#include <vector>

#include "common/mods/fake_game_backend.h"
#include "common/mods/mod_manager.h"

namespace mods_test {

namespace fs = std::filesystem;
using namespace gtasamf;
using namespace gtasamf::mods;

struct CLine {
  eLogLevel m_Level;
  std::string m_Event, m_Message;
};

struct CModsFixture {
  fs::path m_Root;
  CFakeGameBackend m_Game;
  std::vector<CLine> m_Lines;
  CModManager m_Manager{
      m_Game, [this](eLogLevel l, const char *pE, const std::string &m) {
        m_Lines.push_back({l, pE, m});
      }};

  CModsFixture() {
    std::random_device rd;
    m_Root = fs::temp_directory_path() /
             ("gtasamf-mods-" + std::to_string(rd()) + std::to_string(rd()));
    fs::create_directories(m_Root / "mods");
    fs::create_directories(m_Root / "gtasamf");
  }
  ~CModsFixture() {
    m_Manager.Stop();
    std::error_code ec;
    fs::remove_all(m_Root, ec);
  }

  CModManagerConfig Config(bool devMode = false) const {
    CModManagerConfig c;
    c.m_Paths.m_ModsDir = m_Root / "mods";
    c.m_Paths.m_StateDir = m_Root / "gtasamf";
    c.m_bDevMode = devMode;
    return c;
  }

  // Copies tests/host/mods/<id> into the scratch mods folder (as <folder>,
  // default the id).
  void Install(const std::string &id, const std::string &folder = "") {
    fs::copy(fs::path(GTASAMF_TEST_MODS_DIR) / id,
             m_Root / "mods" / (folder.empty() ? id : folder),
             fs::copy_options::recursive);
  }

  bool Start(bool devMode = false) { return m_Manager.Start(Config(devMode)); }

  // Starts a game: the next frame() is its first.
  void RunFrames(int n, float dt = 1.0f / 30.0f) {
    m_Game.m_bRunning = true;
    for (int i = 0; i < n; ++i) {
      ++m_Game.m_nFrames;
      m_Game.m_nTimeMs += static_cast<int64_t>(dt * 1000);
      m_Manager.Frame(dt);
    }
  }

  std::vector<CLine> Events(const std::string &event) const {
    std::vector<CLine> out;
    for (const CLine &l : m_Lines)
      if (l.m_Event == event)
        out.push_back(l);
    return out;
  }
  // The MOD_LOG texts of one mod, without the "id=<id> " prefix.
  std::vector<std::string> ModLog(const std::string &id) const {
    std::vector<std::string> out;
    std::string prefix = "id=" + id + " ";
    for (const CLine &l : m_Lines)
      if (l.m_Event == "MOD_LOG" && l.m_Message.rfind(prefix, 0) == 0)
        out.push_back(l.m_Message.substr(prefix.size()));
    return out;
  }
  bool Has(const std::string &event, const std::string &part) const {
    for (const CLine &l : m_Lines)
      if (l.m_Event == event && l.m_Message.find(part) != std::string::npos)
        return true;
    return false;
  }
  // The index of the first line with this event and text, or -1.
  int IndexOf(const std::string &event, const std::string &part = "") const {
    for (size_t i = 0; i < m_Lines.size(); ++i)
      if (m_Lines[i].m_Event == event &&
          m_Lines[i].m_Message.find(part) != std::string::npos)
        return static_cast<int>(i);
    return -1;
  }
};

} // namespace mods_test
