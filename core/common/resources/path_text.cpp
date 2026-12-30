// Spec 008: paths as text (path_text.h).
#include "common/resources/path_text.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace gtasamf::resources {

std::optional<std::string> ansi(const std::filesystem::path &p) {
#if defined(_WIN32)
  const std::wstring &w = p.native();
  if (w.empty())
    return std::string();
  BOOL lossy = FALSE;
  const int n = WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, w.data(),
                                    int(w.size()), nullptr, 0, nullptr, &lossy);
  if (n <= 0 || lossy)
    return std::nullopt;
  std::string out(std::size_t(n), '\0');
  WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, w.data(), int(w.size()),
                      out.data(), n, nullptr, &lossy);
  if (lossy)
    return std::nullopt;
  return out;
#else
  return utf8(p);
#endif
}

} // namespace gtasamf::resources
