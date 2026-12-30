// WAMR's API for the core's mod code. WAMR is linked statically into every core
// variant: its functions are neither imported from nor exported by a DLL (on
// MSVC, wasm_export.h would otherwise mark them __declspec(dllimport)). The
// same empty definition is passed to WAMR's own sources.
#pragma once

#ifndef WASM_RUNTIME_API_EXTERN
#define WASM_RUNTIME_API_EXTERN
#endif
#include "wasm_export.h"
