#!/usr/bin/env python3
"""Fixes the uses tools/rename.py's clang-tidy run leaves behind, from the compiler's errors.

usage: rename_fixups.py RENAMES.tsv < BUILD-LOG

clang-tidy doesn't rename a use that reaches a declaration through a using-declaration (`using gtasamf::Mod;`), nor a
token inside a macro's body. The build then fails at each such use; this reads the errors and renames the token at
the error's line and column:
- "did you mean 'NEW'" when NEW is the old name renamed (tools/rename.py's same_name);
- "no member named 'OLD' in 'T'" when rename.py's list (RENAMES.tsv, old<TAB>new,new...) has one new name for OLD,
  or, in an enum (T's last part starts with e), its one UPPER_CASE name.
Run the build again after it until no error is left that it can fix; what it can't is printed.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rename import same_name  # noqa: E402

ERROR = re.compile(r"^(?P<file>[^:\s]+):(?P<line>\d+):(?P<col>\d+): error: (?P<msg>.*)$")
MEAN = re.compile(r"'(?P<old>[A-Za-z_][A-Za-z0-9_]*)'.*did you mean '(?:[A-Za-z0-9_]+::)*(?P<new>[A-Za-z_][A-Za-z0-9_]*)'")
MEMBER = re.compile(r"no (?:member|type) named '(?P<old>[A-Za-z_][A-Za-z0-9_]*)' in (?:namespace )?'(?P<in>[^']+)'")
UNKNOWN = re.compile(r"(?:unknown type name|use of undeclared identifier) '(?P<old>[A-Za-z_][A-Za-z0-9_]*)'")


def main():
    renames = {}
    with open(sys.argv[1]) as f:
        for line in f:
            old, _, new = line.rstrip("\n").partition("\t")
            renames[old] = new.split(",")
    edits = collections.defaultdict(dict)  # file -> {(line, col): (old, new)}
    words = collections.defaultdict(dict)  # file -> {old: new}: inside a macro's expansion, the whole file
    left = []
    for text in sys.stdin:
        m = ERROR.match(text.strip())
        if not m:
            continue
        msg, new = m["msg"], None
        mean = MEAN.search(msg)
        member = MEMBER.search(msg)
        if mean and same_name(mean["old"], mean["new"]):
            old, new = mean["old"], mean["new"]
        elif member and member["old"] in renames:
            old = member["old"]
            names = renames[old]
            if member["in"].split("::")[-1].startswith("e"):
                names = [n for n in names if n.isupper()]
            if len(names) == 1:
                new = names[0]
        if new is None:
            unknown = UNKNOWN.search(msg) or member
            names = renames.get(unknown["old"], []) if unknown else []
            if member and member["in"].split("::")[-1].startswith("e"):
                names = [n for n in names if n.isupper()]
            elif member:
                names = [n for n in names if n.startswith("m_")]
            if len(names) == 1:
                words[m["file"]][unknown["old"]] = names[0]
                continue
        if new is None:
            left.append(text.strip())
            continue
        edits[m["file"]][(int(m["line"]), int(m["col"]))] = (old, new)
    fixed = 0
    for path, places in edits.items():
        if not os.path.exists(path):
            continue
        with open(path, encoding="utf-8") as f:
            lines = f.readlines()
        # right to left within a line, so earlier columns stay valid
        for (ln, col), (old, new) in sorted(places.items(), key=lambda p: (p[0][0], -p[0][1])):
            s = lines[ln - 1]
            i = col - 1
            if s[i:i + len(old)] == old and not (s[i + len(old):i + len(old) + 1].isalnum()):
                lines[ln - 1] = s[:i] + new + s[i + len(old):]
                fixed += 1
        with open(path, "w", encoding="utf-8") as f:
            f.writelines(lines)
    for path, names in words.items():
        if not os.path.exists(path):
            continue
        with open(path, encoding="utf-8") as f:
            text = f.read()
        for old, new in names.items():
            text, n = re.subn(r"(?<![A-Za-z0-9_])" + re.escape(old) + r"(?![A-Za-z0-9_])", new, text)
            fixed += n
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
    for text in sorted(set(left)):
        print(text)
    print(f"{fixed} use(s) renamed in {len(edits)} file(s)", file=sys.stderr)


if __name__ == "__main__":
    main()
