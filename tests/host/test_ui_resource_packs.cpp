// 008 T023: the Resource packs page's rows and reordering
// (contracts/window.md).
#include "doctest.h"

#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/ui/ui_resource_packs.h"
#include "resources_fixture.h"

using namespace gtasamf;
using namespace gtasamf::resources;
using resources_test::CScratch;

TEST_CASE(
    "resource packs page: rows in order with counts, the mod tag, problems") {
  CScratch s;
  s.Write("packs/high/pack.ini", "[pack]\nname = High Pack\n");
  s.Write("packs/high/models/hud.txd", "h");
  s.Write("packs/low/models/hud.txd", "l");
  s.Write("packs/low/models/fonts.txd", "f");
  s.Write("packs/low/data/main.scm", "d");
  s.Write("mods/m1/resources/models/gta3.img/bmx.txd", "b");
  auto found =
      Discover(s.m_Root / "packs",
               {{"m1", "Mod One", "", "", "", s.m_Root / "mods/m1/resources"}});
  auto idx =
      BuildIndex(found, {{"high", true}, {"low", true}, {"mod:m1", false}});
  std::vector<ui::CPackRow> rows = ui::PackRows(idx.get());
  REQUIRE(rows.size() == 3);
  CHECK(rows[0].m_Name == "High Pack");
  CHECK(rows[0].m_Folder == "high");
  CHECK(rows[0].m_bOn);
  CHECK(rows[1].m_nFiles == 2);
  CHECK(rows[1].m_nInUse == 1);
  REQUIRE(rows[1].m_Overridden.size() == 1);
  CHECK(rows[1].m_Overridden[0] == "name|hud.txd");
  REQUIRE(rows[1].m_Problems.size() == 1);
  CHECK(rows[1].m_Problems[0] == "data/main.scm: data-file-not-supported");
  CHECK(rows[2].m_bIsMod);
  CHECK(rows[2].m_Name == "Mod One");
  CHECK(rows[2].m_Folder == "mods/m1/resources");
  CHECK_FALSE(rows[2].m_bOn);
  CHECK(ui::PackRows(nullptr).empty());
}

TEST_CASE("resource packs page: up, down and the toggle") {
  std::vector<CListItem> order = {{"a", true}, {"b", true}, {"c", false}};
  auto up = ui::MoveItem(order, 2, -1);
  CHECK(up[1].m_Id == "c");
  CHECK(up[2].m_Id == "b");
  auto top = ui::MoveItem(order, 0, -1); // clamped
  CHECK(top[0].m_Id == "a");
  auto down = ui::MoveItem(order, 0, +5);
  CHECK(down[2].m_Id == "a");
  CHECK(ui::MoveItem(order, 9, 1)[0].m_Id == "a");
  auto on = ui::ToggleItem(order, 2, true);
  CHECK(on[2].m_bEnabled);
  CHECK_FALSE(order[2].m_bEnabled);
}
