#include <windows.h>

void gtasamf_core_on_process_detach(bool processExit);

// Does nothing on attach beyond what the CRT needs (research R4): the loader
// drives startup.
BOOL WINAPI DllMain(HINSTANCE pInstance, DWORD reason, LPVOID pReserved) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(pInstance);
  else if (reason == DLL_PROCESS_DETACH)
    gtasamf_core_on_process_detach(pReserved != nullptr);
  return TRUE;
}
