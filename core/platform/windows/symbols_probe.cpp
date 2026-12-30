// Test only, built with GTASAMF_TEST_SYMBOL_PROBE (specs/003-asi-symbol-loading
// quickstart S2, research R9): proves that names resolve to the right addresses
// in the running game by reading three statically initialised data through
// looked-up names. Reads only; calls no game code. Never part of a release
// core.
#include <cstdio>
#include <cstring>
#include <string>

#include "symbols_win32.h"

namespace gtasamf::pc {
namespace {

std::string fmt_float(float v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%g", static_cast<double>(v));
  return buf;
}

void probe_floats(const SymbolTable &table, PlatformServices &log,
                  const char *name, const float *expected, std::size_t count) {
  LookupResult r = table.lookup(name);
  std::string want;
  for (std::size_t i = 0; i < count; ++i)
    want += (i ? "," : "") + fmt_float(expected[i]);
  if (r.status != LookupStatus::Found) {
    log.write(LogLevel::Error, "SYMBOLS_PROBE",
              std::string(symbol_display(name)) + "=" + to_string(r.status) +
                  " expected=" + want + " mismatch");
    return;
  }
  const auto *p =
      reinterpret_cast<const float *>(static_cast<std::uintptr_t>(r.address));
  std::string got;
  bool ok = true;
  for (std::size_t i = 0; i < count; ++i) {
    float v;
    std::memcpy(&v, p + i, sizeof(v));
    got += (i ? "," : "") + fmt_float(v);
    ok = ok && v == expected[i];
  }
  log.write(ok ? LogLevel::Info : LogLevel::Error, "SYMBOLS_PROBE",
            std::string(symbol_display(name)) + "=" + got +
                " expected=" + want + (ok ? " ok" : " mismatch"));
}

void probe_int(const SymbolTable &table, PlatformServices &log,
               const char *name, int expected) {
  LookupResult r = table.lookup(name);
  std::string want = std::to_string(expected);
  if (r.status != LookupStatus::Found) {
    log.write(LogLevel::Error, "SYMBOLS_PROBE",
              std::string(symbol_display(name)) + "=" + to_string(r.status) +
                  " expected=" + want + " mismatch");
    return;
  }
  int v;
  std::memcpy(
      &v,
      reinterpret_cast<const void *>(static_cast<std::uintptr_t>(r.address)),
      sizeof(v));
  log.write(v == expected ? LogLevel::Info : LogLevel::Error, "SYMBOLS_PROBE",
            std::string(symbol_display(name)) + "=" + std::to_string(v) +
                " expected=" + want + (v == expected ? " ok" : " mismatch"));
}

} // namespace

void run_symbols_probe(const SymbolTable &table, PlatformServices &log) {
  // Exact linker names, as the decomp's symbols file spells them (fixture,
  // research R9). ms_fPedNominalRadius, not CRenderer::ms_lodDistScale: the
  // game sets ms_lodDistScale from the player's draw distance before the ASI
  // loader (dinput8) loads the core (2026-12-23, S2: 1.8)
  static const float radius[] = {0.35f}; // PedGeometryAnalyser.cpp:39
  static const float fire[] = {1.16f, 1.08f, 1.0f, 0.92f,
                               0.84f}; // AEFireAudioEntity.cpp:12
  probe_floats(
      table, log,
      GTASAMF_SYMBOL("CPedGeometryAnalyser::ms_fPedNominalRadius",
                     "?ms_fPedNominalRadius@CPedGeometryAnalyser@@2MA"),
      radius, 1);
  probe_floats(table, log,
               GTASAMF_SYMBOL("gfFireFrequencyVariations",
                              "?gfFireFrequencyVariations@@3PAMA"),
               fire, 5);
  probe_int(table, log,
            GTASAMF_SYMBOL(
                "CPedAcquaintanceScanner::ms_iAcquaintanceScanPeriod",
                "?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA"),
            500); // PedIntelligence.cpp:116
}

} // namespace gtasamf::pc
