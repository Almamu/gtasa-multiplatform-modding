// Identification of an embedding host from its declaration (data-model.md,
// DeclaredClassification). Pure. Only the embedded core (and host tests) build
// this.
#pragma once

#include <span>
#include <string>
#include <string_view>

#include "common/core_start.h"
#include "gtasamf/boundary.h"

namespace gtasamf {

struct CDeclaredIdentity {
  std::string m_Product, m_Version, m_Revision, m_Target;
};

struct CDeclaredMatch {
  bool m_bSupported = false;
  std::string m_Reason; // empty when supported
};

// Products an embedding host may declare. sa_modern is the only one.
std::span<const std::string_view> KnownProducts();

// Rules in order; the first failing one gives the reason. identity == nullptr:
// no declaration.
CDeclaredMatch ClassifyDeclared(const CDeclaredIdentity *pIdentity,
                                std::string_view coreTarget,
                                std::span<const std::string_view> products);

// The embedded core's identification step: reads info.entrypoint / info.host
// (ABI 1.1).
CIdentification IdentifyDeclared(const gtasamf_loader_info &info);

} // namespace gtasamf
