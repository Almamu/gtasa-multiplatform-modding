/* 006 T036: grows its memory a page at a time until the core refuses (16 MiB),
 * then logs how far it got and keeps running: running out of memory is a failed
 * request, not a fault. */
#include "gtasamf_rt.h"
#include <gtasamf/mod/gtasamf.h>
void gtasamf_on_loaded(int32_t api_minor) {
  (void)api_minor;
  while (__builtin_wasm_memory_grow(0, 1) != (__SIZE_TYPE__)-1) {
  }
  gtasamf_logf(GTASAMF_LOG_INFO, "memory pages=%d",
               (int)__builtin_wasm_memory_size(0));
}
static int frames;
void gtasamf_on_frame(float dt) {
  (void)dt;
  if (++frames == 3)
    gtasamf_logf(GTASAMF_LOG_INFO, "still running");
}
