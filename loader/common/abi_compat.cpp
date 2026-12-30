#include "abi_compat.h"

gtasamf_abi_result gtasamf_abi_check(gtasamf_u16 loader_major,
                                     gtasamf_u16 loader_minor,
                                     gtasamf_u16 core_major,
                                     gtasamf_u16 core_minor) {
  if (core_major > loader_major)
    return GTASAMF_ABI_LOADER_OUTDATED;
  if (core_major < loader_major)
    return GTASAMF_ABI_CORE_OUTDATED;
  if (core_minor < loader_minor)
    return GTASAMF_ABI_CORE_OUTDATED;
  return GTASAMF_ABI_OK;
}

const char *gtasamf_abi_result_name(gtasamf_abi_result r) {
  switch (r) {
  case GTASAMF_ABI_OK:
    return "ok";
  case GTASAMF_ABI_LOADER_OUTDATED:
    return "loader-outdated";
  default:
    return "core-outdated";
  }
}
