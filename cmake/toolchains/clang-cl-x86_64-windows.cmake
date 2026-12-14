# Cross toolchain: clang-cl + lld-link targeting 64-bit x86 Windows (windows-x64, embedded core).
set(GTASAMF_CLANG_CL_TRIPLE x86_64-pc-windows-msvc)
set(GTASAMF_XWIN_ARCH x86_64)
set(GTASAMF_XWIN_ARCH_PROCESSOR AMD64)
include("${CMAKE_CURRENT_LIST_DIR}/clang-cl-windows-common.cmake")
