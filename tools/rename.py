#!/usr/bin/env python3
"""Renames identifiers to docs/code-style.md's naming with clang-tidy's readability-identifier-naming.

usage: rename.py -p BUILD [--jobs N] [--dry-run] [PATH...]

BUILD is a CMake build folder with compile_commands.json. Every unit of core/ and tests/ it compiles (or only those
under the PATHs given) is checked against tools/naming.yaml; the fixes of all the units are exported, merged and
applied together (clang-apply-replacements), so a header renamed by one unit and used by another is renamed
consistently in both. The loader is left out (it compiles as C++98 with VS.NET 2002, constitution Principle II), and
so are the C ABI (`gtasamf_` functions, include/'s headers) and the code .clang-format-ignore lists.

clang-tidy writes type letters from its own table (u8, i32, u64, sz...); before the fixes are applied, every integer
letter becomes docs/code-style.md's `n` and a C string's `sz` its `p`. Constants come out as K_NAME from kName; the K_
is dropped.

--dry-run writes the merged renames (old -> new, by file) to stdout and changes nothing.

Units the build doesn't compile (the Windows backend on Linux) aren't renamed here: apply the printed renames to them
by hand, or run this on a build that compiles them. It needs clang-tidy and clang-apply-replacements 21.1.8
(`nix shell nixpkgs#llvmPackages_21.clang-tools`), and PyYAML.
"""
import argparse
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor


ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FOLDERS = ("core/", "tests/")
CONFIG = os.path.join(ROOT, "tools", "naming.yaml")

# clang-tidy's integer and string letters -> the guide's (after m_ / ms_ / p)
LETTERS = [
    (re.compile(r"^(m_|ms_)(?:u8|u16|u32|u64|i8|i16|i32|i64|ui|ul|ull|ll|us|ush|uc|ush|u|i|l|s|by|w|dw|n)(?=[A-Z])"),
     r"\1n"),
    (re.compile(r"^(m_|ms_)(?:sz|wsz|str)(?=[A-Z])"), r"\1p"),
    (re.compile(r"^(m_|ms_)(?:p[a-z0-9]+|fn)(?=[A-Z])"), r"\1p"),
    (re.compile(r"^p(?:u8|u16|u32|u64|i8|i16|i32|i64|sz|fn|c|v)(?=[A-Z])"), "p"),
]
CONSTANT = re.compile(r"^K_([A-Z0-9_]+)$")


def tool(name):
    exe = shutil.which(name)
    if not exe:
        sys.exit(f"rename.py: needs {name} 21.1.8: nix shell nixpkgs#llvmPackages_21.clang-tools")
    return exe


def left_out(rel):
    if not rel.startswith(FOLDERS):
        return True
    with open(os.path.join(ROOT, ".clang-format-ignore")) as f:
        patterns = [l.strip() for l in f if l.strip() and not l.startswith("#")]
    import fnmatch
    return any(fnmatch.fnmatch(rel, p) for p in patterns)


def units(build, paths):
    with open(os.path.join(build, "compile_commands.json")) as f:
        entries = json.load(f)
    out, seen = [], set()
    for e in entries:
        path = os.path.normpath(os.path.join(e["directory"], e["file"]))
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        if rel in seen or left_out(rel):
            continue
        if paths and not any(rel == p or rel.startswith(p.rstrip("/") + "/") for p in paths):
            continue
        seen.add(rel)
        out.append(path)
    return out


def fix_text(text):
    for pattern, repl in LETTERS:
        text = pattern.sub(repl, text)
    m = CONSTANT.match(text)
    return m.group(1) if m else text


def spelled(r):
    """The text a replacement replaces."""
    try:
        with open(r["FilePath"], "rb") as src:
            src.seek(r["Offset"])
            return src.read(r["Length"]).decode(errors="replace")
    except OSError:
        return "?"


def same_name(old, new):
    """Whether `new` is `old` with prefixes, type letters or another case (one ends the other, letters only)."""
    a = re.sub(r"[^a-z0-9]", "", old.lower())
    b = re.sub(r"[^a-z0-9]", "", new.lower())
    return bool(a) and bool(b) and (a.endswith(b) or b.endswith(a))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("-p", dest="builds", action="append", default=[], help="a build folder (repeatable)")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--export-only", metavar="DIR", help="only write clang-tidy's fixes to DIR (another machine's"
                        " units: the Windows backend), for --fixes")
    parser.add_argument("--fixes", metavar="DIR", action="append", default=[], help="fixes --export-only wrote")
    parser.add_argument("--map", metavar="FROM=TO", action="append", default=[],
                        help="the other machine's checkout path FROM is this one's TO, in --fixes' paths")
    parser.add_argument("--extra-arg", action="append", default=[], help="passed to clang-tidy (--target=...)")
    parser.add_argument("paths", nargs="*")
    args = parser.parse_args()
    tidy = tool("clang-tidy")
    paths = [os.path.relpath(os.path.abspath(p), ROOT).replace(os.sep, "/") for p in args.paths]
    work = [(os.path.abspath(b), f) for b in args.builds for f in units(os.path.abspath(b), paths)]
    # a unit compiled by several builds is checked in each: their defines differ (the embed build's #if sections)
    if not work and not args.fixes:
        sys.exit("rename.py: no unit to rename")
    out = args.export_only or tempfile.mkdtemp(prefix="rename-")
    os.makedirs(out, exist_ok=True)
    broken = []

    def run(item):
        i, (build, path) = item
        result = subprocess.run([tidy, "-p", build, "--quiet", f"--config-file={CONFIG}",
                                 *[f"--extra-arg={a}" for a in args.extra_arg],
                                 f"--export-fixes={out}/{i}.yaml", path], cwd=ROOT, capture_output=True, text=True)
        # a unit that doesn't compile gives only some of its renames
        if "clang-diagnostic-error" in result.stdout:
            broken.append(os.path.relpath(path, ROOT))

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        list(pool.map(run, enumerate(work)))
    if broken:
        sys.exit("rename.py: these units don't compile, so nothing was renamed: " + ", ".join(sorted(broken)))
    if args.export_only:
        print(f"{len(work)} unit(s) exported to {out}")
        return 0
    import yaml
    apply = tool("clang-apply-replacements")
    maps = [m.split("=", 1) for m in args.map]

    def mapped(path):
        for a, b in maps:
            if path.replace("\\", "/").lower().startswith(a.replace("\\", "/").lower()):
                return b + path.replace("\\", "/")[len(a):]
        return path

    for n, folder in enumerate(args.fixes):
        for name in glob.glob(os.path.join(folder, "*.yaml")):
            with open(name) as f:
                doc = yaml.safe_load(f) or {}
            doc["MainSourceFile"] = mapped(doc.get("MainSourceFile", ""))
            for d in doc.get("Diagnostics", []):
                msg = d.get("DiagnosticMessage", {})
                msg["FilePath"] = mapped(msg.get("FilePath", ""))
                for r in msg.get("Replacements", []) or []:
                    r["FilePath"] = mapped(r["FilePath"])
            with open(os.path.join(out, f"fixes{n}-{os.path.basename(name)}"), "w") as f:
                yaml.safe_dump(doc, f, sort_keys=False)

    renames = {}
    for name in glob.glob(os.path.join(out, "*.yaml")):
        with open(name) as f:
            doc = yaml.safe_load(f) or {}
        # a diagnostic is one symbol: if any of its places is outside core/ and tests/ (a third-party header reached
        # as core/../third_party/..., the C ABI in include/, the loader), the symbol isn't ours and keeps its name
        kept = []
        for d in doc.get("Diagnostics", []):
            places = d.get("DiagnosticMessage", {}).get("Replacements", []) or []
            if any(left_out(os.path.relpath(os.path.realpath(r["FilePath"]), ROOT).replace(os.sep, "/"))
                   for r in places):
                continue
            # a rename is the old name with prefixes and another case; a place where it isn't (a template parameter F
            # renamed after the function it's instantiated with) is clang-tidy following an instantiation: that
            # place keeps its text
            d["DiagnosticMessage"]["Replacements"] = [
                r for r in places if same_name(spelled(r), fix_text(r["ReplacementText"]))]
            kept.append(d)
        doc["Diagnostics"] = kept
        for d in kept:
            for r in d.get("DiagnosticMessage", {}).get("Replacements", []) or []:
                try:
                    with open(r["FilePath"], "rb") as src:
                        src.seek(r["Offset"])
                        old = src.read(r["Length"]).decode(errors="replace")
                except OSError:
                    old = "?"
                new = fix_text(r["ReplacementText"])
                # a name already starting with the prefix's letter (Cached, policy): clang-tidy takes that letter for
                # the prefix and makes CAched, pOlicy; the guide's names are CCached, pPolicy
                for prefix in ("C", "p", "e"):
                    if (len(old) > 1 and old[0] == prefix and old[1].islower()
                            and new == prefix + old[1].upper() + old[2:]):
                        new = prefix + old[0].upper() + old[1:]
                r["ReplacementText"] = new
                renames.setdefault(old, set()).add(r["ReplacementText"])
        with open(name, "w") as f:
            yaml.safe_dump(doc, f, sort_keys=False)
    if args.dry_run:
        for old in sorted(renames):
            print(f"{old} -> {', '.join(sorted(renames[old]))}")
        return 0
    result = subprocess.run([apply, out], cwd=ROOT, capture_output=True, text=True)
    sys.stderr.write(result.stdout + result.stderr)
    with open(os.path.join(out, "renames.tsv"), "w") as f:
        for old in sorted(renames):
            f.write(f"{old}\t{','.join(sorted(renames[old]))}\n")
    print(f"{len(renames)} names renamed in {len(work)} unit(s); the list: {out}/renames.tsv")
    return result.returncode


if __name__ == "__main__":
    sys.exit(main())
