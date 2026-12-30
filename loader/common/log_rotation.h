// Log rotation decision (contracts/log-format.md): keep the current session
// plus one previous. C++98, pure: the loader carries out the actions with Win32
// file APIs.
#ifndef GTASAMF_LOADER_LOG_ROTATION_H
#define GTASAMF_LOADER_LOG_ROTATION_H

enum gtasamf_rotation_action {
  GTASAMF_ROT_DELETE_PREV = 1,
  GTASAMF_ROT_RENAME_CURRENT_TO_PREV = 2,
  GTASAMF_ROT_CREATE_CURRENT = 3
};

struct gtasamf_rotation_plan_t {
  int count;
  gtasamf_rotation_action actions[3];
};

gtasamf_rotation_plan_t gtasamf_rotation_plan(bool current_exists,
                                              bool prev_exists);

#endif
