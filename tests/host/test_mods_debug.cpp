// 006 T054: the debug menu (US5) over a real mod: conformance-c registers an int (5, 0..10), a float
// (0.5, 0..1), a toggle, a text ("hello", 32 bytes) and an action (KS_DEBUG_ACTION). The menu reads
// them from the mod's memory, writes changes there between frames, runs the action, drops a mod's
// entries when it unloads, and shows every mod's state and time per frame.
#include "doctest.h"

#include <algorithm>
#include <cstring>

#include "../../mods/conformance-c/known_state.h"
#include "common/ui/ui_debug_menu.h"
#include "mods_fixture.h"

using namespace mods_test;
using namespace gtasamf::ui;

namespace {

const DebugRow* row(const DebugSection& s, const std::string& name)
{
    for (const DebugRow& r : s.rows)
        if (r.name == name) return &r;
    return nullptr;
}

const DebugSection* section(const std::vector<DebugSection>& all, const std::string& id)
{
    for (const DebugSection& s : all)
        if (s.id == id) return &s;
    return nullptr;
}

} // namespace

TEST_CASE("debug menu: a mod's entries under its name, read from its memory and written back")
{
    ModsFixture f;
    f.install("conformance-c");
    REQUIRE(f.start());
    REQUIRE(f.has("MOD_LOADED", "id=conformance-c"));

    auto all = debug_sections(f.manager);
    const DebugSection* s = section(all, "conformance-c");
    REQUIRE(s);
    CHECK(s->name == "Conformance (C)");
    REQUIRE(s->rows.size() == 5); // the refused ones (a backwards range, a late one) aren't there
    const DebugRow* i = row(*s, "an int");
    const DebugRow* fl = row(*s, "a float");
    const DebugRow* b = row(*s, "a toggle");
    const DebugRow* t = row(*s, "a text");
    const DebugRow* a = row(*s, "press me");
    REQUIRE((i && fl && b && t && a));
    CHECK(i->kind == gtasamf::mods::DebugKind::I32);
    CHECK(i->i == 5);
    CHECK(i->imin == 0);
    CHECK(i->imax == 10);
    CHECK(fl->f == doctest::Approx(0.5f));
    CHECK(b->i == 0);
    CHECK(t->text == "hello");
    CHECK(t->capacity == 32);
    CHECK(a->action == KS_DEBUG_ACTION);

    // changes go to the mod's memory: what the menu reads back on the next frame
    CHECK(debug_set_i32(f.manager, s->owner, i->handle, 8));
    CHECK(debug_set_i32(f.manager, s->owner, i->handle - 1, 8) == false); // not a live handle
    CHECK(debug_set_f32(f.manager, s->owner, fl->handle, 7.0f));          // clamped to 1
    CHECK(debug_set_bool(f.manager, s->owner, b->handle, true));
    CHECK(debug_set_text(f.manager, s->owner, t->handle, std::string(100, 'x'))); // cut to 31 + NUL
    CHECK(debug_set_i32(f.manager, s->owner, fl->handle, 1) == false);           // the wrong kind
    const gtasamf::mods::OwnerId owner = s->owner;
    const gtasamf::mods::Handle hi = i->handle;
    f.run_frames(2);
    all = debug_sections(f.manager);
    s = section(all, "conformance-c");
    REQUIRE(s);
    CHECK(row(*s, "an int")->i == 8);
    CHECK(row(*s, "a float")->f == doctest::Approx(1.0f));
    CHECK(row(*s, "a toggle")->i == 1);
    CHECK(row(*s, "a text")->text == std::string(31, 'x'));
    CHECK(debug_set_i32(f.manager, owner, hi, -40)); // clamped to 0
    CHECK(debug_sections(f.manager)[0].rows[0].i == 0);

    // the action reaches the mod
    f.manager.debug_action(owner, KS_DEBUG_ACTION);
    CHECK(f.has("MOD_LOG", "id=conformance-c PASS on_debug_action"));

    // disabled: its entries are gone from the menu, and writes are refused
    REQUIRE(f.manager.set_enabled("conformance-c", false));
    CHECK(section(debug_sections(f.manager), "conformance-c") == nullptr);
    CHECK(debug_set_i32(f.manager, owner, hi, 3) == false);
    CHECK_FALSE(f.has("MOD_FAULT", "conformance-c"));
}

TEST_CASE("debug menu: the framework's section lists every mod with its state and time per frame")
{
    ModsFixture f;
    f.install("conformance-c");
    f.install("test-lifecycle");
    f.install("fault-trap");
    REQUIRE(f.start());
    f.run_frames(10);
    const auto rows = framework_rows(f.manager);
    REQUIRE(rows.size() == 3);
    auto find = [&](const std::string& id) {
        return *std::find_if(rows.begin(), rows.end(), [&](const FrameworkRow& r) { return r.id == id; });
    };
    CHECK(find("conformance-c").state == "running");
    CHECK(find("conformance-c").frames == 10);
    CHECK(find("test-lifecycle").frames == 10);
    CHECK(find("fault-trap").state.rfind("stopped after a fault: ", 0) == 0);
    CHECK(find("fault-trap").faults == 1);
}
