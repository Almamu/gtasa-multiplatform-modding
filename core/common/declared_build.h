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

struct DeclaredIdentity {
  std::string product, version, revision, target;
};

struct DeclaredMatch {
  bool supported = false;
  std::string reason; // empty when supported
};

// Products an embedding host may declare. sa_modern is the only one.
std::span<const std::string_view> known_products();

// Rules in order; the first failing one gives the reason. identity == nullptr:
// no declaration.
DeclaredMatch classify_declared(const DeclaredIdentity *identity,
                                std::string_view core_target,
                                std::span<const std::string_view> products);

// The embedded core's identification step: reads info.entrypoint / info.host
// (ABI 1.1).
Identification identify_declared(const gtasamf_loader_info &info);

} // namespace gtasamf
