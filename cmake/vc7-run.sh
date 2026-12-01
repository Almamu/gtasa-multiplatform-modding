#!/bin/sh
# Runs one VS.NET 2002 tool (cl, link) under wine, on non-Windows hosts.
# The wine server and its background services are started first with nothing attached to our
# output: started by the tool itself, they would keep the build's output pipe open, and ninja or
# execute_process would wait for the server to exit (same approach as gtasa-pc-matching).
# Expects WINEPREFIX, INCLUDE and LIB in the environment (set by cmake/Vc7.cmake).
set -u
tool=$1
shift
mkdir -p "$WINEPREFIX"
wineserver -p300 </dev/null >/dev/null 2>&1 || true
wine cmd /c exit </dev/null >/dev/null 2>&1 || true
exec wine "$tool" "$@"
