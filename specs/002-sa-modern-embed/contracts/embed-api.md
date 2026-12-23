# Contract: Embed API (host → gtasamf)

**Header**: `include/gtasamf/embed.h`. It compiles as C89 and C++98, and needs only
`gtasamf/types.h`. A host links the CMake target `gtasamf_embed` (research R1).

## Functions

```c
typedef struct gtasamf_embed_host {
    gtasamf_u32 struct_size;   /* sizeof(gtasamf_embed_host) as built by the host */
    const char* product;       /* UTF-8, "sa_modern" */
    const char* version;       /* UTF-8, the host's release version */
    const char* revision;      /* UTF-8, the host's source commit */
    const char* user_dir;      /* UTF-8, per-user data folder. Required on Linux/macOS,
                                  ignored on Windows (may be NULL) */
    /* gtasamf 0.3 (gtasamf#4), read only when struct_size >= GTASAMF_EMBED_HOST_V2_SIZE: */
    gtasamf_host_log_fn log;   /* optional: the host's logger, gets each session-log line */
    void* log_user;            /* passed back to log */
} gtasamf_embed_host;

/* Starts the framework once per process. Returns GTASAMF_START_READY / _REFUSED / _FAILED.
   Never throws, never aborts, never shows UI. A second call returns the first result. */
gtasamf_i32 gtasamf_embed_start(const gtasamf_embed_host* host);

/* Stops the framework. Idempotent, and safe without a prior start. Also registered with atexit()
   by gtasamf_embed_start. */
void gtasamf_embed_stop(void);
```

- **Calling convention and threads**: `__cdecl` on Windows. Call both functions from the thread
  that runs the game's entry function.
- **Ownership**: the host's strings only need to live for the duration of the call. `log` and
  `log_user` must stay valid until `gtasamf_embed_stop` returns.
- **The host's logger** (0.3): called with each line written to `session.log` (glue and core),
  the same text without its CRLF, from start to the end of stop, on the thread that logs it. It
  must be thread-safe, must not block and must not call into gtasamf. `session.log` is still
  written. See [docs/embedding.md](../../../docs/embedding.md#the-hosts-logger).
- **When to call**: `gtasamf_embed_start` is called before the game's own initialisation
  (`rsINITIALIZE`), and only when the process will run as a game, not in modes such as
  `--diagnose` (research R6).
- **Failure**: the host never needs to act on the return value. It's for the host's own logs
  only.

## Windows-only export (research R8)

```c
/* Exported from the host executable (__declspec(dllexport)) by the glue's object. */
void __cdecl gtasamf_embed_note_entrypoint(const char* kind, const char* path);
```

- **Who calls it**: an ASI loader of ABI ≥ 1.1 calls it, through
  `GetProcAddress(GetModuleHandleW(NULL), "gtasamf_embed_note_entrypoint")`, before doing
  anything else. If the function is found, the loader stops there: it loads no core, takes no
  mutex and writes no log.
- **What it does**: it records a `DUPLICATE` in the embedded session, either at once or right
  after `SESSION_START` (data-model: EmbedSession, pending notes).
- **Safety**: it is safe to call under the Windows loader lock. It does only kernel32 file
  appends, and creates no threads or DLL loads.

## sa_modern integration (in sa_modern's own PR)

| Where | Change |
|-------|--------|
| `.gitmodules`, `thirdparty/gtasamf` | the submodule, at a recorded gtasamf revision |
| `port/linux/CMakeLists.txt` | `set(GTASAMF_EMBED_ONLY ON)`, `add_subdirectory(...)`, link `gtasamf_embed`, version/revision definitions |
| `tools/windows.py` (and ide/vs2025) | build `gtasamf_embed` with CMake in the vcvars environment, add the `.lib` to the link |
| `src/Game/win/osw.cpp` `WinMain` | `gtasamf_embed_start` after `isAlreadyRunning()`; `gtasamf_embed_stop` after the final `rsTERMINATE` |
| `port/linux/platform/osw_linux.cpp` `main` | `gtasamf_embed_start` after `PortSelectDataDirectory` with `user_dir = PortUserDirectory()`; stop after the final `rsTERMINATE` |
