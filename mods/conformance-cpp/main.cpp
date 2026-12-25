// 006 T023: the C++ conformance mod. The same checks as the C mod (conformance_checks.h compiles
// as C++), plus what C++ adds over C: a static constructor, a class, a template and new/delete
// over the SDK's allocator. No exceptions and no RTTI (compiled mods can't use them).
#define CONFORMANCE_LANG "cpp"
#include "../conformance-c/conformance_checks.h"

void* operator new(size_t n) { return malloc(n); }
void* operator new[](size_t n) { return malloc(n); }
void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }
void operator delete[](void* p) noexcept { free(p); }
void operator delete[](void* p, size_t) noexcept { free(p); }

namespace {

int g_constructed = 0;

struct StaticInit {
    StaticInit() { g_constructed = 42; }
};
StaticInit g_static_init; // run by the module's constructors (__wasm_call_ctors)

template <typename T, int N>
class Ring {
public:
    void push(const T& v) { items_[count_++ % N] = v; }
    T sum() const
    {
        T s{};
        for (int i = 0; i < (count_ < N ? count_ : N); ++i) s += items_[i];
        return s;
    }

private:
    T items_[N]{};
    int count_ = 0;
};

class FrameTimes {
public:
    void add(float dt) { ring_.push(dt); }
    float total() const { return ring_.sum(); }

private:
    Ring<float, 8> ring_;
};

FrameTimes* g_times = nullptr;

} // namespace

extern "C" {

void gtasamf_on_loaded(int32_t api_minor)
{
    conformance_on_loaded(api_minor);
    check(g_constructed == 42, "cpp.static_constructor", g_constructed);
    g_times = new FrameTimes();
    check(g_times != nullptr, "cpp.new", 0);
    auto add = [](int a, int b) { return a + b; };
    check(add(2, 3) == 5, "cpp.lambda", add(2, 3));
}

void gtasamf_on_game_start(int32_t started_mid_game) { conformance_on_game_start(started_mid_game); }

void gtasamf_on_frame(float dt)
{
    conformance_on_frame(dt);
    if (g_times) g_times->add(dt);
}

void gtasamf_on_game_end(void)
{
    conformance_on_game_end();
    check(g_times && g_times->total() > 0.0f, "cpp.template_class", 0);
}

void gtasamf_on_debug_action(int32_t id) { conformance_on_debug_action(id); }

void gtasamf_on_unloading(void)
{
    delete g_times;
    g_times = nullptr;
    check(true, "cpp.delete", 0);
    conformance_on_unloading();
}

} // extern "C"
