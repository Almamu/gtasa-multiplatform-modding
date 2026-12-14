// T008: the core's and the embed glue's target names come from the same compiler macros.
#include "doctest.h"

#include <string>

#include "common/target.h"
#include "embed_target.h"

TEST_CASE("core and glue agree on the target")
{
    CHECK(std::string(gtasamf::core_target()) == GTASAMF_EMBED_TARGET);
}

TEST_CASE("host target name")
{
#if defined(__linux__) && defined(__x86_64__)
    CHECK(std::string(gtasamf::core_target()) == "linux-x86_64");
#elif defined(__linux__) && defined(__i386__)
    CHECK(std::string(gtasamf::core_target()) == "linux-i386");
#else
    CHECK(std::string(gtasamf::core_target()).size() > 0);
#endif
}
