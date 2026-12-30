#include "log_rotation.h"

gtasamf_rotation_plan_t gtasamf_rotation_plan(bool current_exists,
                                              bool prev_exists) {
  gtasamf_rotation_plan_t plan;
  plan.count = 0;
  if (current_exists) {
    if (prev_exists)
      plan.actions[plan.count++] = GTASAMF_ROT_DELETE_PREV;
    plan.actions[plan.count++] = GTASAMF_ROT_RENAME_CURRENT_TO_PREV;
  }
  plan.actions[plan.count++] = GTASAMF_ROT_CREATE_CURRENT;
  return plan;
}
