# CTest game_values_import (spec 007, T008): cmake/ImportGameValues.cmake on small fixture dumps.
# Usage: cmake -DROOT=<repo> -DTMP=<scratch dir> -P test_game_values_import.cmake
cmake_policy(VERSION 3.20)
set(D "${ROOT}/tests/host/data/enums")
file(REMOVE_RECURSE "${TMP}")
file(MAKE_DIRECTORY "${TMP}")
set(FAILED "")

# Runs the import; OUT_RC and OUT_LOG get its exit code and output.
function(import sets pc android tsv)
  execute_process(COMMAND "${CMAKE_COMMAND}" -DSETS=${sets} -DPC=${pc} -DANDROID=${android} -DPS2=${D}/ps2.enums
                          -DTSV=${tsv} -DOVERRIDES=${TMP}/none -DREPORT=${TMP}/report.txt -DVERSION=1.1
                          -P ${ROOT}/cmake/ImportGameValues.cmake
                  RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)
  set(OUT_RC "${rc}" PARENT_SCOPE)
  set(OUT_LOG "${out}${err}" PARENT_SCOPE)
endfunction()
macro(check what)
  if(NOT (${ARGN}))
    list(APPEND FAILED "${what}")
  endif()
endmacro()
# Expects the import to fail, naming `text`, and to leave `tsv` as it was.
function(expect_failure name sets pc android tsv text)
  set(before "")
  if(EXISTS "${tsv}")
    file(READ "${tsv}" before)
  endif()
  import("${sets}" "${pc}" "${android}" "${tsv}")
  set(after "")
  if(EXISTS "${tsv}")
    file(READ "${tsv}" after)
  endif()
  string(REGEX REPLACE "[ \t\r\n]+" " " flat "${OUT_LOG}") # CMake wraps long messages
  string(FIND "${flat}" "${text}" at)
  if(OUT_RC EQUAL 0 OR at LESS 0 OR NOT before STREQUAL after)
    set(FAILED "${FAILED};${name}: expected a failure naming '${text}' and no write (rc ${OUT_RC}):\n${OUT_LOG}" PARENT_SCOPE)
  endif()
endfunction()
# A copy of a fixture dump with each REPLACE pair applied (old, new; an empty new drops the line).
function(variant out src)
  file(READ "${src}" t)
  set(args "${ARGN}")
  while(args)
    list(POP_FRONT args old new)
    string(REPLACE "${old}" "${new}" t "${t}")
  endwhile()
  file(WRITE "${out}" "${t}")
endfunction()

# 1. The fixtures import as expected.tsv; the report lists what's left out and PS2's difference.
import("${D}/fixture.sets" "${D}/pc.enums" "${D}/android.enums" "${TMP}/out.tsv")
check("fixtures: the import failed:\n${OUT_LOG}" OUT_RC EQUAL 0)
execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${TMP}/out.tsv" "${D}/expected.tsv" RESULT_VARIABLE same)
check("fixtures: ${TMP}/out.tsv differs from tests/host/data/enums/expected.tsv" same EQUAL 0)
file(READ "${TMP}/report.txt" report)
foreach(line "differs: colours COLOUR_BLUE (@COLOUR_RED): 1 on PC, 2 on Android, left out"
             "missing in fixture-android: colours NUM_THINGS"
             "ps2 differs: radio RS_OFF (eRadio): 13 on PC and Android, 12 on PS2")
  string(FIND "${report}" "${line}" at)
  check("fixtures: the report doesn't say '${line}':\n${report}" at GREATER -1)
endforeach()

# 2. Each failure writes nothing and names the problem.
file(READ "${D}/fixture.sets" sets)
file(WRITE "${TMP}/missing.sets" "${sets}set bad : a source no dump has\n  from eNope\n")
expect_failure(missing_source "${TMP}/missing.sets" "${D}/pc.enums" "${D}/android.enums" "${TMP}/new.tsv"
               "source eNope isn't in the PC dump")
file(WRITE "${TMP}/list.sets" "${sets}set list : not a set's name\n  from @FAT\n")
expect_failure(reserved_set_name "${TMP}/list.sets" "${D}/pc.enums" "${D}/android.enums" "${TMP}/new.tsv"
               "'list' can't be a set's name")
set(ak "eWeapon\tWEAPON_AK47\t30\tW.h\toriginal\n")
variant("${TMP}/clash-pc.enums" "${D}/pc.enums" "${ak}" "${ak}eWeapon\tWEAPON_ak47\t31\tW.h\toriginal\n")
variant("${TMP}/clash-android.enums" "${D}/android.enums" "${ak}" "${ak}eWeapon\tWEAPON_ak47\t31\tW.h\toriginal\n")
expect_failure(spelling_clash "${D}/fixture.sets" "${TMP}/clash-pc.enums" "${TMP}/clash-android.enums" "${TMP}/new.tsv"
               "both spell as 'ak47'")
string(REPLACE "set stats : names with no prefix\n  from @FAT\n" "" macro_sets "${sets}")
file(WRITE "${TMP}/macro.sets" "${macro_sets}set stats : names with no prefix\n  from @FAT\n  rename MUSCLE fat_muscle : test\nset stats_fat : makes a C name stats' does\n  from @FAT\n")
expect_failure(c_name_clash "${TMP}/macro.sets" "${D}/pc.enums" "${D}/android.enums" "${TMP}/new.tsv"
               "both make the C name GTASAMF_GAME_STATS_FAT_MUSCLE")
check("a failing import wrote ${TMP}/new.tsv" NOT EXISTS "${TMP}/new.tsv")

# 3. Released entries (out.tsv is the release record from here on).
file(COPY_FILE "${TMP}/out.tsv" "${TMP}/released.tsv")
variant("${TMP}/gone-pc.enums" "${D}/pc.enums" "${ak}" "")
variant("${TMP}/gone-android.enums" "${D}/android.enums" "${ak}" "")
expect_failure(released_gone "${D}/fixture.sets" "${TMP}/gone-pc.enums" "${TMP}/gone-android.enums" "${TMP}/released.tsv"
               "weapons.ak47 (WEAPON_AK47) was released and isn't in the dumps any more")
string(REPLACE "  from eWeapon strip WEAPON_\n" "  from eWeapon strip WEAPON_\n  keep ak47 : test\n" keep_sets "${sets}")
file(WRITE "${TMP}/keep.sets" "${keep_sets}")
import("${TMP}/keep.sets" "${TMP}/gone-pc.enums" "${TMP}/gone-android.enums" "${TMP}/released.tsv")
file(READ "${TMP}/released.tsv" kept)
string(FIND "${kept}" "weapons\tak47\tWEAPON_AK47\t30\t1.1\tkept\n" at)
check("keep: the released entry isn't kept (rc ${OUT_RC}):\n${OUT_LOG}" OUT_RC EQUAL 0 AND at GREATER -1)
file(COPY_FILE "${TMP}/out.tsv" "${TMP}/released.tsv")
set(ak31 "eWeapon\tWEAPON_AK47\t31\tW.h\toriginal\n")
variant("${TMP}/changed-pc.enums" "${D}/pc.enums" "${ak}" "${ak31}")
variant("${TMP}/changed-android.enums" "${D}/android.enums" "${ak}" "${ak31}")
expect_failure(released_changed "${D}/fixture.sets" "${TMP}/changed-pc.enums" "${TMP}/changed-android.enums"
               "${TMP}/released.tsv" "weapons.ak47 (WEAPON_AK47) was released as 30 and is now 31")
# the same dumps again: nothing changes (the import is reproducible against its own release record)
import("${D}/fixture.sets" "${D}/pc.enums" "${D}/android.enums" "${TMP}/released.tsv")
execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${TMP}/released.tsv" "${D}/expected.tsv" RESULT_VARIABLE same)
check("reimport: the definition changed" OUT_RC EQUAL 0 AND same EQUAL 0)

if(FAILED)
  string(REPLACE ";" "\n" m "${FAILED}")
  message(FATAL_ERROR "game_values_import:\n${m}")
endif()
message(STATUS "game_values_import: ok")
