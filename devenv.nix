{ pkgs, lib, config, ... }:

{
  # Toolchain for gtasamf (research R11). Versions are not pinned (constitution v2.2.1);
  # what matters is documented in specs/001-pc-bootstrap/quickstart.md.
  packages = with pkgs; [
    cmake
    ninja
    clang                                   # host compiler for the host tests
    (lib.lowPrio llvmPackages.clang-unwrapped) # clang-cl, for the i686 Windows core
    lld                                     # lld-link
    llvm                                    # llvm-rc, llvm-lib
    xwin                                    # Windows SDK + MSVC CRT/STL for clang-cl
    wineWowPackages.stable                  # runs VS.NET 2002's cl/link for the loader
  ];

  env.GTASAMF_XWIN_ROOT = "${config.devenv.root}/deps/xwin";
  env.GTASAMF_VC7_ROOT = "${config.devenv.root}/deps/vc7";

  # Downloading the SDK means accepting Microsoft's license: run it yourself.
  # SDK 10.0.22621: xwin 0.9's newest manifest SDK has no x86 libraries.
  scripts.fetch-xwin.exec = ''
    xwin --accept-license --cache-dir "$DEVENV_ROOT/deps/.xwin-cache" --arch x86,x86_64 \
      --sdk-version 10.0.22621 splat --output "$DEVENV_ROOT/deps/xwin"
  '';
}
