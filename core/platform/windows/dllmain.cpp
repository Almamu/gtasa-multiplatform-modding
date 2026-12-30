#include <windows.h>

void gtasamf_core_on_process_detach(bool process_exit);

// Does nothing on attach beyond what the CRT needs (research R4): the loader
// drives startup.
BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(instance);
  else if (reason == DLL_PROCESS_DETACH)
    gtasamf_core_on_process_detach(reserved != nullptr);
  return TRUE;
}
