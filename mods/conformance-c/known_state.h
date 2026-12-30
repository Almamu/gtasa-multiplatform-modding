/* The fake backend's known state for the conformance mods (spec 006, tasks
 * T023, T028a). The host test (tests/host/test_mods_conformance.cpp) puts
 * exactly this in the fake backend and sets the mod's setting
 * conformance.strict = 1; the mods then check these values. In game, without
 * the setting, they check plausibility instead. Plain C, shared by the mods and
 * the host test. */
#ifndef GTASAMF_CONFORMANCE_KNOWN_STATE_H
#define GTASAMF_CONFORMANCE_KNOWN_STATE_H

#define KS_POS_X 100.0f
#define KS_POS_Y -200.0f
#define KS_POS_Z 10.5f
#define KS_HEALTH 75.0f
#define KS_ARMOUR 50.0f
#define KS_MONEY 12345
#define KS_WANTED 2
#define KS_VEHICLE 411 /* an Infernus */
#define KS_GLOBAL_I32_INDEX 3
#define KS_GLOBAL_I32 7
#define KS_GLOBAL_F32_INDEX 4
#define KS_GLOBAL_F32 2.5f
#define KS_STAT_ID 22
#define KS_STAT 12.0f
#define KS_ZONES 2
#define KS_ZONE0_X 10.0f
#define KS_ZONE0_Y 20.0f
#define KS_ZONE0_OWNER 1 /* Grove */
#define KS_ZONE0_GROVE_DENSITY 200
#define KS_TAGS 2 /* tag 0 is collected, tag 1 isn't */
#define KS_TAG0_X 1.0f
#define KS_DEBUG_ACTION 7 /* the action the host test presses */

#endif
