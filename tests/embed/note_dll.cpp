// Test DLL (002 task T038): does on load exactly what a 1.1 gtasamf.asi does in a game that
// embeds gtasamf: find the exe's gtasamf_embed_note_entrypoint export, report itself, stand aside.
#include <windows.h>

#include "gtasamf/embed.h"

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        gtasamf_embed_note_fn note =
            (gtasamf_embed_note_fn)GetProcAddress(GetModuleHandleW(NULL), GTASAMF_EMBED_NOTE_NAME);
        if (note) {
            char path[MAX_PATH];
            GetModuleFileNameA(self, path, MAX_PATH);
            note("asi", path);
        }
    }
    return TRUE;
}
