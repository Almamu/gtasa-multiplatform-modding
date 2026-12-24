#include "hook_dispatch.h"

#include <windows.h>

namespace gtasamf::pc {
namespace {

DispatchContext* g_ctx = nullptr;
thread_local bool t_in_dispatch = false; // a hooked function called from the framework's own code
bool g_have_first = false;
std::uint32_t g_first = 0, g_last = 0;

// C++ exceptions: false when the work threw.
bool run_cpp(DispatchContext* ctx, HookPointId point, std::size_t target)
{
    try {
        ctx->work(point, target, ctx->user);
        return true;
    } catch (...) {
        return false;
    }
}

// SEH faults, in a frame without C++ objects as __try requires: 0 ok, 1 threw, 2 faulted.
int run_guarded(DispatchContext* ctx, HookPointId point, std::size_t target, unsigned long* code)
{
    __try {
        return run_cpp(ctx, point, target) ? 0 : 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        *code = GetExceptionCode();
        return 2;
    }
}

std::uint64_t micros_since(const LARGE_INTEGER& t0)
{
    LARGE_INTEGER t1, f;
    QueryPerformanceCounter(&t1);
    QueryPerformanceFrequency(&f);
    return static_cast<std::uint64_t>((t1.QuadPart - t0.QuadPart) * 1000000 / f.QuadPart);
}

} // namespace

void set_dispatch(DispatchContext* ctx)
{
    g_ctx = ctx;
    g_have_first = false;
    g_first = g_last = 0;
}

void dispatch(std::size_t target)
{
    DispatchContext* ctx = g_ctx;
    if (!ctx || !ctx->registry || t_in_dispatch) return;
    if (target >= ctx->registry->targets().size()) return;
    t_in_dispatch = true;
    LARGE_INTEGER t0;
    QueryPerformanceCounter(&t0);

    const HookPointId point = ctx->registry->targets()[target].point;
    if (point == HookPointId::PerFrame && ctx->frame_counter) {
        const std::uint32_t v = *ctx->frame_counter;
        if (!g_have_first) {
            g_first = v;
            g_have_first = true;
        }
        g_last = v;
    }
    if (ctx->work && !ctx->registry->disabled(point)) {
        unsigned long code = 0;
        const int r = run_guarded(ctx, point, target, &code);
        if (r != 0) {
            ctx->registry->disable(point); // research R7: once, then the point's work stops
            if (ctx->fault) {
                char what[48];
                if (r == 1)
                    lstrcpyA(what, "exception");
                else
                    wsprintfA(what, "seh 0x%08lx", code);
                ctx->fault(point, what, ctx->user);
            }
        }
    }
    ctx->registry->fired(target, micros_since(t0));
    t_in_dispatch = false;
}

long long game_frames()
{
    if (!g_ctx || !g_ctx->frame_counter || !g_have_first) return -1;
    return static_cast<long long>(g_last - g_first) + 1;
}

} // namespace gtasamf::pc
