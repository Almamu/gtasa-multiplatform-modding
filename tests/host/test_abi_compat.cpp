// T024 / T047: loader <-> core ABI compatibility rule (contracts/loader-core-abi.md).
#include "doctest.h"

#include <string>

#include "abi_compat.h"

TEST_CASE("compatible: same major and core minor >= loader minor")
{
    CHECK(gtasamf_abi_check(1, 0, 1, 0) == GTASAMF_ABI_OK);
    CHECK(gtasamf_abi_check(1, 0, 1, 3) == GTASAMF_ABI_OK);
    CHECK(gtasamf_abi_check(2, 1, 2, 1) == GTASAMF_ABI_OK);
}

TEST_CASE("mismatches name the outdated side")
{
    CHECK(gtasamf_abi_check(1, 0, 2, 0) == GTASAMF_ABI_LOADER_OUTDATED);
    CHECK(gtasamf_abi_check(2, 0, 1, 5) == GTASAMF_ABI_CORE_OUTDATED);
    CHECK(gtasamf_abi_check(1, 3, 1, 2) == GTASAMF_ABI_CORE_OUTDATED);
    CHECK(gtasamf_abi_check(1, 0, 0, 9) == GTASAMF_ABI_CORE_OUTDATED);
}

TEST_CASE("result names match the log contract")
{
    CHECK(std::string(gtasamf_abi_result_name(GTASAMF_ABI_OK)) == "ok");
    CHECK(std::string(gtasamf_abi_result_name(GTASAMF_ABI_LOADER_OUTDATED)) == "loader-outdated");
    CHECK(std::string(gtasamf_abi_result_name(GTASAMF_ABI_CORE_OUTDATED)) == "core-outdated");
}
