// 008 T023: the Resource packs page's rows and reordering (contracts/window.md).
#include "doctest.h"

#include "common/resources/index.h"
#include "common/resources/packs.h"
#include "common/ui/ui_resource_packs.h"
#include "resources_fixture.h"

using namespace gtasamf;
using namespace gtasamf::resources;
using resources_test::Scratch;

TEST_CASE("resource packs page: rows in order with counts, the mod tag, problems")
{
    Scratch s;
    s.write("packs/high/pack.ini", "[pack]\nname = High Pack\n");
    s.write("packs/high/models/hud.txd", "h");
    s.write("packs/low/models/hud.txd", "l");
    s.write("packs/low/models/fonts.txd", "f");
    s.write("packs/low/data/x.dat", "d");
    s.write("mods/m1/resources/models/gta3.img/bmx.txd", "b");
    auto found = discover(s.root / "packs", {{"m1", "Mod One", "", "", "", s.root / "mods/m1/resources"}});
    auto idx = build_index(found, {{"high", true}, {"low", true}, {"mod:m1", false}});
    std::vector<ui::PackRow> rows = ui::pack_rows(idx.get());
    REQUIRE(rows.size() == 3);
    CHECK(rows[0].name == "High Pack");
    CHECK(rows[0].folder == "high");
    CHECK(rows[0].on);
    CHECK(rows[1].files == 2);
    CHECK(rows[1].in_use == 1);
    REQUIRE(rows[1].overridden.size() == 1);
    CHECK(rows[1].overridden[0] == "models/hud.txd");
    REQUIRE(rows[1].problems.size() == 1);
    CHECK(rows[1].problems[0] == "data/x.dat: data-file-not-supported");
    CHECK(rows[2].is_mod);
    CHECK(rows[2].name == "Mod One");
    CHECK(rows[2].folder == "mods/m1/resources");
    CHECK_FALSE(rows[2].on);
    CHECK(ui::pack_rows(nullptr).empty());
}

TEST_CASE("resource packs page: up, down and the toggle")
{
    std::vector<ListItem> order = {{"a", true}, {"b", true}, {"c", false}};
    auto up = ui::move_item(order, 2, -1);
    CHECK(up[1].id == "c");
    CHECK(up[2].id == "b");
    auto top = ui::move_item(order, 0, -1); // clamped
    CHECK(top[0].id == "a");
    auto down = ui::move_item(order, 0, +5);
    CHECK(down[2].id == "a");
    CHECK(ui::move_item(order, 9, 1)[0].id == "a");
    auto on = ui::toggle_item(order, 2, true);
    CHECK(on[2].enabled);
    CHECK_FALSE(order[2].enabled);
}
