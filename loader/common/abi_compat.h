// Loader-side handshake compatibility rule (contracts/loader-core-abi.md).
// C++98, pure.
#ifndef GTASAMF_LOADER_ABI_COMPAT_H
#define GTASAMF_LOADER_ABI_COMPAT_H

#include "gtasamf/types.h"

enum gtasamf_abi_result {
  GTASAMF_ABI_OK = 0,
  GTASAMF_ABI_LOADER_OUTDATED = 1,
  GTASAMF_ABI_CORE_OUTDATED = 2
};

// Compatible iff majors are equal and the core's minor >= the loader's minor.
gtasamf_abi_result gtasamf_abi_check(gtasamf_u16 loader_major,
                                     gtasamf_u16 loader_minor,
                                     gtasamf_u16 core_major,
                                     gtasamf_u16 core_minor);

// "ok", "loader-outdated" or "core-outdated".
const char *gtasamf_abi_result_name(gtasamf_abi_result r);

#endif
