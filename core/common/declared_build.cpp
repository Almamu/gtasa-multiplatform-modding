#include "common/declared_build.h"

#include <array>

#include "common/target.h"

namespace gtasamf {

std::span<const std::string_view> KnownProducts() {
  static constexpr std::array<std::string_view, 1> PRODUCTS{"sa_modern"};
  return PRODUCTS;
}

CDeclaredMatch ClassifyDeclared(const CDeclaredIdentity *pId,
                                std::string_view coreTarget,
                                std::span<const std::string_view> products) {
  if (!pId)
    return {false, "no identity from an embedding host"};
  bool known = false;
  for (auto p : products)
    known = known || (!pId->m_Product.empty() && p == pId->m_Product);
  if (!known)
    return {false, "unknown product '" + pId->m_Product + "'"};
  if (pId->m_Version.empty())
    return {false, "incomplete identity: missing version"};
  if (pId->m_Revision.empty())
    return {false, "incomplete identity: missing revision"};
  if (pId->m_Target != coreTarget)
    return {false, "target mismatch: declared " + pId->m_Target +
                       ", core built for " + std::string(coreTarget)};
  return {true, {}};
}

CStartupDecision DecideStartup(const CDeclaredMatch &match) {
  if (match.m_bSupported)
    return {CORE_OUTCOME_READY, LOG_LEVEL_INFO, "supported build"};
  return {CORE_OUTCOME_REFUSED, LOG_LEVEL_WARN, match.m_Reason};
}

namespace {

std::string Text(const char *pS) { return pS ? pS : ""; }

} // namespace

CIdentification IdentifyDeclared(const gtasamf_loader_info &info) {
  if (info.struct_size < GTASAMF_LOADER_INFO_V1_1_SIZE)
    return {{CORE_OUTCOME_FAILED, LOG_LEVEL_ERROR,
             "embedded core needs ABI 1.1 info"},
            "source=declared error=\"embedded core needs ABI 1.1 info\""};

  CDeclaredIdentity id;
  const CDeclaredIdentity *pDeclared = nullptr;
  if (info.entrypoint == GTASAMF_ENTRYPOINT_EMBEDDED && info.host &&
      info.host->struct_size >= GTASAMF_HOST_IDENTITY_V1_1_SIZE) {
    id = {Text(info.host->product), Text(info.host->version),
          Text(info.host->revision), Text(info.host->target)};
    pDeclared = &id;
  }
  CDeclaredMatch match =
      ClassifyDeclared(pDeclared, CoreTarget(), KnownProducts());
  std::string detected =
      "source=declared product=" + id.m_Product + " version=" + id.m_Version +
      " revision=" + id.m_Revision + " target=" + id.m_Target +
      " class=" + (match.m_bSupported ? "supported" : "refused");
  return {DecideStartup(match), detected};
}

} // namespace gtasamf
