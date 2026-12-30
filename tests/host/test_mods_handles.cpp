// 006 T012: opaque handles (core/common/mods/handles.h): owner-bound,
// generations, limits.
#include "doctest.h"

#include <string>

#include "common/mods/handles.h"

using namespace gtasamf::mods;

TEST_CASE("a handle works only for its owner while it lives") {
  CHandleTable<std::string> t(MAX_BLIPS);
  auto h = t.Create(1, "blip");
  REQUIRE(h);
  CHECK(*h != 0);
  REQUIRE(t.Get(1, *h));
  CHECK(*t.Get(1, *h) == "blip");
  CHECK(t.Get(2, *h) == nullptr); // another mod's
  CHECK(t.Get(1, 0) == nullptr);
  CHECK(t.Get(1, 12345) == nullptr); // made up
  CHECK(t.Get(1, -1) == nullptr);
  CHECK(t.Remove(1, *h));
  CHECK(t.Get(1, *h) == nullptr); // removed
  CHECK_FALSE(t.Remove(1, *h));
}

TEST_CASE("a reused slot gets a new generation: stale handles stay dead") {
  CHandleTable<int> t(MAX_TEXTURES);
  Handle first = *t.Create(1, 10);
  t.Remove(1, first);
  Handle second = *t.Create(1, 20);
  CHECK((first & 0xFFFF) == (second & 0xFFFF)); // same slot
  CHECK(first != second);
  CHECK(t.Get(1, first) == nullptr);
  CHECK(*t.Get(1, second) == 20);
}

TEST_CASE(
    "limits are per mod: blips 64, textures 32, page 1, debug entries 128") {
  struct CL {
    size_t m_nLimit;
  } limits[] = {{MAX_BLIPS}, {MAX_TEXTURES}, {MAX_PAGES}, {MAX_DEBUG_ENTRIES}};
  CHECK(MAX_BLIPS == 64);
  CHECK(MAX_TEXTURES == 32);
  CHECK(MAX_PAGES == 1);
  CHECK(MAX_DEBUG_ENTRIES == 128);
  for (const CL &l : limits) {
    CHandleTable<int> t(l.m_nLimit);
    for (size_t i = 0; i < l.m_nLimit; ++i)
      REQUIRE(t.Create(1, 0));
    CHECK_FALSE(t.Create(1, 0)); // mod 1 is full
    CHECK(t.Create(2, 0));       // mod 2 isn't
    CHECK(t.Count(1) == l.m_nLimit);
  }
}

TEST_CASE("removing an owner's handles calls back for each and frees them") {
  CHandleTable<int> t(MAX_BLIPS);
  t.Create(1, 1);
  t.Create(1, 2);
  Handle other = *t.Create(2, 3);
  int removed = 0;
  t.RemoveOwner(1, [&](int &v) { removed += v; });
  CHECK(removed == 3);
  CHECK(t.Count(1) == 0);
  CHECK(*t.Get(2, other) == 3);
}
