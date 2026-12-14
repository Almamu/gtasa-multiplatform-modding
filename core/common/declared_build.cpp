#include "common/declared_build.h"

#include <array>

#include "common/target.h"

namespace gtasamf {

std::span<const std::string_view> known_products()
{
    static constexpr std::array<std::string_view, 1> products{"sa_modern"};
    return products;
}

DeclaredMatch classify_declared(const DeclaredIdentity* id, std::string_view core_target,
                                std::span<const std::string_view> products)
{
    if (!id) return {false, "no identity from an embedding host"};
    bool known = false;
    for (auto p : products) known = known || (!id->product.empty() && p == id->product);
    if (!known) return {false, "unknown product '" + id->product + "'"};
    if (id->version.empty()) return {false, "incomplete identity: missing version"};
    if (id->revision.empty()) return {false, "incomplete identity: missing revision"};
    if (id->target != core_target)
        return {false, "target mismatch: declared " + id->target + ", core built for " +
                           std::string(core_target)};
    return {true, {}};
}

StartupDecision decide_startup(const DeclaredMatch& match)
{
    if (match.supported) return {CoreOutcome::Ready, LogLevel::Info, "supported build"};
    return {CoreOutcome::Refused, LogLevel::Warn, match.reason};
}

namespace {

std::string text(const char* s) { return s ? s : ""; }

} // namespace

Identification identify_declared(const gtasamf_loader_info& info)
{
    if (info.struct_size < GTASAMF_LOADER_INFO_V1_1_SIZE)
        return {{CoreOutcome::Failed, LogLevel::Error, "embedded core needs ABI 1.1 info"},
                "source=declared error=\"embedded core needs ABI 1.1 info\""};

    DeclaredIdentity id;
    const DeclaredIdentity* declared = nullptr;
    if (info.entrypoint == GTASAMF_ENTRYPOINT_EMBEDDED && info.host &&
        info.host->struct_size >= GTASAMF_HOST_IDENTITY_V1_1_SIZE) {
        id = {text(info.host->product), text(info.host->version), text(info.host->revision),
              text(info.host->target)};
        declared = &id;
    }
    DeclaredMatch match = classify_declared(declared, core_target(), known_products());
    std::string detected = "source=declared product=" + id.product + " version=" + id.version +
                           " revision=" + id.revision + " target=" + id.target +
                           " class=" + (match.supported ? "supported" : "refused");
    return {decide_startup(match), detected};
}

} // namespace gtasamf
