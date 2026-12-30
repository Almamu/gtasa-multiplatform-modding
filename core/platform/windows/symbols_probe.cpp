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

std::string FmtFloat(float v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%g", static_cast<double>(v));
  return buf;
}

void ProbeFloats(const CSymbolTable &table, CPlatformServices &log,
                 const char *pName, const float *pExpected, size_t count) {
  CLookupResult r = table.Lookup(pName);
  std::string want;
  for (size_t i = 0; i < count; ++i)
    want += (i ? "," : "") + FmtFloat(pExpected[i]);
  if (r.m_Status != LOOKUP_FOUND) {
    log.Write(LOG_LEVEL_ERROR, "SYMBOLS_PROBE",
              std::string(SymbolDisplay(pName)) + "=" + ToString(r.m_Status) +
                  " expected=" + want + " mismatch");
    return;
  }
  const auto *pValues =
      reinterpret_cast<const float *>(static_cast<uintptr_t>(r.m_nAddress));
  std::string got;
  bool bOk = true;
  for (size_t i = 0; i < count; ++i) {
    float v;
    std::memcpy(&v, pValues + i, sizeof(v));
    got += (i ? "," : "") + FmtFloat(v);
    bOk = bOk && v == pExpected[i];
  }
  log.Write(bOk ? LOG_LEVEL_INFO : LOG_LEVEL_ERROR, "SYMBOLS_PROBE",
            std::string(SymbolDisplay(pName)) + "=" + got +
                " expected=" + want + (bOk ? " ok" : " mismatch"));
}

void ProbeInt(const CSymbolTable &table, CPlatformServices &log,
              const char *pName, int expected) {
  CLookupResult r = table.Lookup(pName);
  std::string want = std::to_string(expected);
  if (r.m_Status != LOOKUP_FOUND) {
    log.Write(LOG_LEVEL_ERROR, "SYMBOLS_PROBE",
              std::string(SymbolDisplay(pName)) + "=" + ToString(r.m_Status) +
                  " expected=" + want + " mismatch");
    return;
  }
  int v;
  std::memcpy(
      &v, reinterpret_cast<const void *>(static_cast<uintptr_t>(r.m_nAddress)),
      sizeof(v));
  log.Write(v == expected ? LOG_LEVEL_INFO : LOG_LEVEL_ERROR, "SYMBOLS_PROBE",
            std::string(SymbolDisplay(pName)) + "=" + std::to_string(v) +
                " expected=" + want + (v == expected ? " ok" : " mismatch"));
}

} // namespace

void RunSymbolsProbe(const CSymbolTable &table, CPlatformServices &log) {
  // Exact linker names, as the decomp's symbols file spells them (fixture,
  // research R9). ms_fPedNominalRadius, not CRenderer::ms_lodDistScale: the
  // game sets ms_lodDistScale from the player's draw distance before the ASI
  // loader (dinput8) loads the core (2026-12-23, S2: 1.8)
  static const float radius[] = {0.35f}; // PedGeometryAnalyser.cpp:39
  static const float fire[] = {1.16f, 1.08f, 1.0f, 0.92f,
                               0.84f}; // AEFireAudioEntity.cpp:12
  ProbeFloats(table, log,
              GTASAMF_SYMBOL("CPedGeometryAnalyser::ms_fPedNominalRadius",
                             "?ms_fPedNominalRadius@CPedGeometryAnalyser@@2MA"),
              radius, 1);
  ProbeFloats(table, log,
              GTASAMF_SYMBOL("gfFireFrequencyVariations",
                             "?gfFireFrequencyVariations@@3PAMA"),
              fire, 5);
  ProbeInt(table, log,
           GTASAMF_SYMBOL(
               "CPedAcquaintanceScanner::ms_iAcquaintanceScanPeriod",
               "?ms_iAcquaintanceScanPeriod@CPedAcquaintanceScanner@@2HA"),
           500); // PedIntelligence.cpp:116
}

} // namespace gtasamf::pc
