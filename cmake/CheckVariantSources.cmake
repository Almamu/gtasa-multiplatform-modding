# CTest guard (002 tasks T029, T054; 003 T022): the embedded core never contains exe hashing, the
# build catalog or the symbols code (002 research R5, 003 R8), and the PC DLL never contains the
# declared-identity code, so no ASI can reach a path that trusts a declaration (002 research R3,
# FR-009). Also checks that
# identify_declared is only called from code compiled for the embedded core. 005 (T031): the UI's PC
# backend (pc_ui) never in gtasamf_embed, its embed API (ui_embed) never in the DLL; common/ui/* in both.
# 006 (T057): the PC game backend (pc_game_backend, pc_gang_wars) never in gtasamf_embed, the fake
# game backend in neither.
# Usage: cmake -DROOT=<repo> -DVARIANTS=<build>/gtasamf_variant_sources.cmake -P CheckVariantSources.cmake

include("${VARIANTS}")
set(_errors "")
foreach(_src IN LISTS EMBED_SOURCES)
  if(_src MATCHES "(exe_fingerprint|sha256|build_catalog|startup_decision_catalog|dllmain)")
    list(APPEND _errors "gtasamf_embed contains ${_src}")
  endif()
  # 003 research R8: the embedded core uses no game addresses, so no symbols code either
  if(_src MATCHES "(symbols_file|symbol_table|symbols_win32|symbols_probe)")
    list(APPEND _errors "gtasamf_embed contains ${_src} (symbols are the PC DLL's only)")
  endif()
  # 004: no hooking in the embedded core (the game calls it); MinHook is the PC DLL's only
  if(_src MATCHES "(hook_registry|hook_patch_win32|hook_dispatch|pc_hook_points|third_party/minhook)")
    list(APPEND _errors "gtasamf_embed contains ${_src} (hooks are the PC DLL's only)")
  endif()
  # 005: the PC backend of the UI reads the game by symbol; the embedded core gets the host's table
  if(_src MATCHES "pc_ui")
    list(APPEND _errors "gtasamf_embed contains ${_src} (the UI's PC backend is the PC DLL's only)")
  endif()
  # 006 (T057): the game backend and gang-war hooks of the PC DLL read the game by symbol; the
  # embedded core gets the host's game table
  if(_src MATCHES "(pc_game_backend|pc_gang_wars)")
    list(APPEND _errors "gtasamf_embed contains ${_src} (the PC game backend is the PC DLL's only)")
  endif()
endforeach()
# 006 (T057): the fake game backend is for the host tests only, never in a shipped core
foreach(_src IN LISTS EMBED_SOURCES DLL_SOURCES)
  if(_src MATCHES "fake_game_backend")
    list(APPEND _errors "a shipped core contains ${_src} (the fake game backend is the host tests' only)")
  endif()
endforeach()
foreach(_src IN LISTS DLL_SOURCES)
  if(_src MATCHES "declared_build")
    list(APPEND _errors "gtasamf-core (DLL) contains ${_src}")
  endif()
  # 005: the embed API's per-frame calls exist only in the embedded core
  if(_src MATCHES "ui_embed")
    list(APPEND _errors "gtasamf-core (DLL) contains ${_src} (the embed API's UI is the embedded core's only)")
  endif()
endforeach()

# identify_declared may only be used inside #if defined(GTASAMF_EMBEDDED) in the Windows backend
# (the POSIX backend is embedded-only).
file(READ "${ROOT}/core/platform/windows/core_entry.cpp" _text)
string(REGEX MATCHALL "#if defined\\(GTASAMF_EMBEDDED\\)[^#]*identify_declared" _guarded "${_text}")
string(REGEX MATCHALL "identify_declared\\(" _uses "${_text}")
list(LENGTH _guarded _ng)
list(LENGTH _uses _nu)
if(NOT _ng EQUAL _nu)
  list(APPEND _errors "core/platform/windows/core_entry.cpp uses identify_declared outside #if defined(GTASAMF_EMBEDDED)")
endif()

if(_errors)
  string(REPLACE ";" "\n  " _msg "${_errors}")
  message(FATAL_ERROR "Variant sources:\n  ${_msg}")
endif()
message(STATUS "variant_sources: ok")
