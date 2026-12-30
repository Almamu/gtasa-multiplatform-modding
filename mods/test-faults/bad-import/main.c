/* 006 T036: imports a function the host interface doesn't define. */
#include <gtasamf/mod/gtasamf.h>
GTASAMF_IMPORT("no_such_function") int32_t gtasamf_no_such_function(void);
void gtasamf_on_loaded(int32_t api_minor) {
  (void)api_minor;
  gtasamf_no_such_function();
}
