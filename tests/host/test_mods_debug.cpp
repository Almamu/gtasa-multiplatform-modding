// 006 T054: the debug menu (US5) over a real mod: conformance-c registers an
// int (5, 0..10), a float (0.5, 0..1), a toggle, a text ("hello", 32 bytes) and
// an action (KS_DEBUG_ACTION). The menu reads them from the mod's memory,
// writes changes there between frames, runs the action, drops a mod's entries
// when it unloads, and shows every mod's state and time per frame.
#include "doctest.h"

#include <algorithm>
#include <cstring>

#include "../../mods/conformance-c/known_state.h"
#include "common/ui/ui_debug_menu.h"
#include "mods_fixture.h"

using namespace mods_test;
using namespace gtasamf::ui;

namespace {

const CDebugRow *Row(const CDebugSection &s, const std::string &name) {
  for (const CDebugRow &r : s.m_Rows)
    if (r.m_Name == name)
      return &r;
  return nullptr;
}

const CDebugSection *Section(const std::vector<CDebugSection> &all,
                             const std::string &id) {
  for (const CDebugSection &s : all)
    if (s.m_Id == id)
      return &s;
  return nullptr;
}

} // namespace

TEST_CASE("debug menu: a mod's entries under its name, read from its memory "
          "and written back") {
  CModsFixture f;
  f.Install("conformance-c");
  REQUIRE(f.Start());
  REQUIRE(f.Has("MOD_LOADED", "id=conformance-c"));

  auto all = DebugSections(f.m_Manager);
  const CDebugSection *pS = Section(all, "conformance-c");
  REQUIRE(pS);
  CHECK(pS->m_Name == "Conformance (C)");
  REQUIRE(pS->m_Rows.size() ==
          5); // the refused ones (a backwards range, a late one) aren't there
  const CDebugRow *pI = Row(*pS, "an int");
  const CDebugRow *pFl = Row(*pS, "a float");
  const CDebugRow *pB = Row(*pS, "a toggle");
  const CDebugRow *pT = Row(*pS, "a text");
  const CDebugRow *pA = Row(*pS, "press me");
  REQUIRE((pI && pFl && pB && pT && pA));
  CHECK(pI->m_Kind == gtasamf::mods::DEBUG_KIND_I32);
  CHECK(pI->m_nI == 5);
  CHECK(pI->m_nImin == 0);
  CHECK(pI->m_nImax == 10);
  CHECK(pFl->m_fF == doctest::Approx(0.5f));
  CHECK(pB->m_nI == 0);
  CHECK(pT->m_Text == "hello");
  CHECK(pT->m_nCapacity == 32);
  CHECK(pA->m_nAction == KS_DEBUG_ACTION);

  // changes go to the mod's memory: what the menu reads back on the next frame
  CHECK(DebugSetI32(f.m_Manager, pS->m_Owner, pI->m_Handle, 8));
  CHECK(DebugSetI32(f.m_Manager, pS->m_Owner, pI->m_Handle - 1, 8) ==
        false); // not a live handle
  CHECK(DebugSetF32(f.m_Manager, pS->m_Owner, pFl->m_Handle,
                    7.0f)); // clamped to 1
  CHECK(DebugSetBool(f.m_Manager, pS->m_Owner, pB->m_Handle, true));
  CHECK(DebugSetText(f.m_Manager, pS->m_Owner, pT->m_Handle,
                     std::string(100, 'x'))); // cut to 31 + NUL
  CHECK(DebugSetI32(f.m_Manager, pS->m_Owner, pFl->m_Handle, 1) ==
        false); // the wrong kind
  const gtasamf::mods::OwnerId owner = pS->m_Owner;
  const gtasamf::mods::Handle hi = pI->m_Handle;
  f.RunFrames(2);
  all = DebugSections(f.m_Manager);
  pS = Section(all, "conformance-c");
  REQUIRE(pS);
  CHECK(Row(*pS, "an int")->m_nI == 8);
  CHECK(Row(*pS, "a float")->m_fF == doctest::Approx(1.0f));
  CHECK(Row(*pS, "a toggle")->m_nI == 1);
  CHECK(Row(*pS, "a text")->m_Text == std::string(31, 'x'));
  CHECK(DebugSetI32(f.m_Manager, owner, hi, -40)); // clamped to 0
  CHECK(DebugSections(f.m_Manager)[0].m_Rows[0].m_nI == 0);

  // the action reaches the mod
  f.m_Manager.DebugAction(owner, KS_DEBUG_ACTION);
  CHECK(f.Has("MOD_LOG", "id=conformance-c PASS on_debug_action"));

  // disabled: its entries are gone from the menu, and writes are refused
  REQUIRE(f.m_Manager.SetEnabled("conformance-c", false));
  CHECK(Section(DebugSections(f.m_Manager), "conformance-c") == nullptr);
  CHECK(DebugSetI32(f.m_Manager, owner, hi, 3) == false);
  CHECK_FALSE(f.Has("MOD_FAULT", "conformance-c"));
}

TEST_CASE("debug menu: the framework's section lists every mod with its state "
          "and time per frame") {
  CModsFixture f;
  f.Install("conformance-c");
  f.Install("test-lifecycle");
  f.Install("fault-trap");
  REQUIRE(f.Start());
  f.RunFrames(10);
  const auto rows = FrameworkRows(f.m_Manager);
  REQUIRE(rows.size() == 3);
  auto find = [&](const std::string &id) {
    return *std::find_if(rows.begin(), rows.end(),
                         [&](const CFrameworkRow &r) { return r.m_Id == id; });
  };
  CHECK(find("conformance-c").m_State == "running");
  CHECK(find("conformance-c").m_nFrames == 10);
  CHECK(find("test-lifecycle").m_nFrames == 10);
  CHECK(find("fault-trap").m_State.rfind("stopped after a fault: ", 0) == 0);
  CHECK(find("fault-trap").m_nFaults == 1);
}
