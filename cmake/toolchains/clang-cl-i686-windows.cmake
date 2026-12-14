# Cross toolchain: clang-cl + lld-link targeting 32-bit x86 Windows (the PC core, windows-x86).
set(GTASAMF_CLANG_CL_TRIPLE i686-pc-windows-msvc)
set(GTASAMF_XWIN_ARCH x86)
set(GTASAMF_XWIN_ARCH_PROCESSOR x86)
include("${CMAKE_CURRENT_LIST_DIR}/clang-cl-windows-common.cmake")
