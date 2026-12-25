// 006 T012: opaque handles (core/common/mods/handles.h): owner-bound, generations, limits.
#include "doctest.h"

#include <string>

#include "common/mods/handles.h"

using namespace gtasamf::mods;

TEST_CASE("a handle works only for its owner while it lives")
{
    HandleTable<std::string> t(kMaxBlips);
    auto h = t.create(1, "blip");
    REQUIRE(h);
    CHECK(*h != 0);
    REQUIRE(t.get(1, *h));
    CHECK(*t.get(1, *h) == "blip");
    CHECK(t.get(2, *h) == nullptr); // another mod's
    CHECK(t.get(1, 0) == nullptr);
    CHECK(t.get(1, 12345) == nullptr); // made up
    CHECK(t.get(1, -1) == nullptr);
    CHECK(t.remove(1, *h));
    CHECK(t.get(1, *h) == nullptr); // removed
    CHECK_FALSE(t.remove(1, *h));
}

TEST_CASE("a reused slot gets a new generation: stale handles stay dead")
{
    HandleTable<int> t(kMaxTextures);
    Handle first = *t.create(1, 10);
    t.remove(1, first);
    Handle second = *t.create(1, 20);
    CHECK((first & 0xFFFF) == (second & 0xFFFF)); // same slot
    CHECK(first != second);
    CHECK(t.get(1, first) == nullptr);
    CHECK(*t.get(1, second) == 20);
}

TEST_CASE("limits are per mod: blips 64, textures 32, page 1, debug entries 128")
{
    struct L {
        std::size_t limit;
    } limits[] = {{kMaxBlips}, {kMaxTextures}, {kMaxPages}, {kMaxDebugEntries}};
    CHECK(kMaxBlips == 64);
    CHECK(kMaxTextures == 32);
    CHECK(kMaxPages == 1);
    CHECK(kMaxDebugEntries == 128);
    for (const L& l : limits) {
        HandleTable<int> t(l.limit);
        for (std::size_t i = 0; i < l.limit; ++i) REQUIRE(t.create(1, 0));
        CHECK_FALSE(t.create(1, 0)); // mod 1 is full
        CHECK(t.create(2, 0));       // mod 2 isn't
        CHECK(t.count(1) == l.limit);
    }
}

TEST_CASE("removing an owner's handles calls back for each and frees them")
{
    HandleTable<int> t(kMaxBlips);
    t.create(1, 1);
    t.create(1, 2);
    Handle other = *t.create(2, 3);
    int removed = 0;
    t.remove_owner(1, [&](int& v) { removed += v; });
    CHECK(removed == 3);
    CHECK(t.count(1) == 0);
    CHECK(*t.get(2, other) == 3);
}
