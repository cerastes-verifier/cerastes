#!/usr/bin/env python3
"""The reserved names that `-O2` alone defines (record 0011 (6), group O): for gcc 16, gcc 15 and clang 21, in C23 and in C++20
over each library, every header of both compilers' own directories, of libc6-dev and libcrypt-dev and of the C++ libraries,
alone and behind <stdlib.h>, <string.h> and <stddef.h>: the macros that `-dM` lists with -O2 and not without.  C23 is read
once more with -D_GNU_SOURCE (g++ defines it itself), for the names that a program which defines it can reach.

    python3 optimized.py <outdir> [jobs]

writes <outdir>/names-optimized.tsv (name, languages, readers, up to three headers), <outdir>/names-optimized-lost.tsv (the
names that a reader defines without -O2 and not with it) and <outdir>/optimized.log (units, runs, the units no reader read).
Needs gcc-16, gcc-15, clang-21 and their libraries; it takes this machine's dpkg lists."""
import collections
import concurrent.futures
import os
import re
import subprocess
import sys
from pathlib import Path

PREFIXES = ["", "stdlib.h", "string.h", "stddef.h"]
COMPILER_DIRS = ["/usr/lib/llvm-21/lib/clang/21/include", "/usr/lib/gcc/x86_64-linux-gnu/16/include",
                 "/usr/lib/gcc/x86_64-linux-gnu/15/include"]
CXX_DIRS = ["/usr/include/c++/16", "/usr/include/c++/16/backward", "/usr/include/c++/15", "/usr/include/c++/15/backward",
            "/usr/lib/llvm-21/include/c++/v1"]
CLANG_GCC = "--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/"

C_READERS = {f"{name}{suffix}": [cc, "-std=c23", "-x", "c", *extra]
             for name, cc in (("gcc16", "gcc-16"), ("gcc15", "gcc-15"), ("clang21", "clang-21"))
             for suffix, extra in (("", []), ("+gnu", ["-D_GNU_SOURCE"]))}
CXX_READERS = {name: [*cmd, "-std=c++20", "-x", "c++"] for name, cmd in (
    ("g++16", ["g++-16"]), ("g++15", ["g++-15"]), ("clang21/libstdc++16", ["clang++-21", CLANG_GCC + "16"]),
    ("clang21/libstdc++15", ["clang++-21", CLANG_GCC + "15"]), ("clang21/libc++", ["clang++-21", "-stdlib=libc++"]))}


def is_header_name(f: str) -> bool:
    b = f.rsplit("/", 1)[-1]
    return (b.endswith(".h") or b.endswith(".hpp") or "." not in b) and not b.startswith("__config") and b != "module.modulemap"


def walk(d: str, skip_cxx: bool):
    for root, dirs, files in os.walk(d):
        rel = os.path.relpath(root, d)
        dirs[:] = sorted(x for x in dirs if not (skip_cxx and (x == "bits" or x.startswith("__"))))
        for f in sorted(files):
            name = f if rel == "." else f"{rel}/{f}"
            if is_header_name(name) and not (skip_cxx and (f.endswith(".tcc") or f.startswith("__"))):
                yield name


def libc_headers() -> set[str]:
    out = set()
    for pkg in ("libc6-dev", "libcrypt-dev"):
        lines = subprocess.run(["dpkg", "-L", pkg], capture_output=True, text=True).stdout.split("\n")
        for line in lines:
            for top in ("/usr/include/x86_64-linux-gnu/", "/usr/include/"):
                if line.endswith(".h") and line.startswith(top):
                    rel = line[len(top):]
                    if not rel.startswith("bits/") and not rel.startswith("gnu/stubs"):
                        out.add(rel)
                    break
    return out


def units(cxx: bool) -> list[tuple[str, str]]:
    headers = libc_headers()
    for d in COMPILER_DIRS:
        headers |= set(walk(d, False))
    if cxx:
        for d in CXX_DIRS:
            headers |= set(walk(d, True))
    out = [("", "")] + [("", p) for p in PREFIXES if p]
    out += [(h, p) for h in sorted(headers) for p in PREFIXES if p != h]
    return out


DEFINE = re.compile(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)")


def names(argv: list[str], unit: tuple[str, str], opt: str) -> set[str] | None:
    header, prefix = unit
    text = (f"#include <{prefix}>\n" if prefix else "") + (f"#include <{header}>\n" if header else "")
    proc = subprocess.run(["nice", "-n", "10", *argv, opt, "-dM", "-E", "-"], input=text, capture_output=True, text=True,
                          errors="replace", timeout=900, env={**os.environ, "LC_ALL": "C"})
    if proc.returncode != 0:
        return None
    return {m.group(1) for m in map(DEFINE.match, proc.stdout.split("\n")) if m}


def main() -> int:
    out = Path(sys.argv[1])
    jobs = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    tasks = [(language, reader, argv, unit)
             for language, readers, cxx in (("C", C_READERS, False), ("C++", CXX_READERS, True))
             for unit in units(cxx) for reader, argv in readers.items()]

    def one(task):
        _language, _reader, argv, unit = task
        plain = names(argv, unit, "-O0")
        if plain is None:
            return None
        optimized = names(argv, unit, "-O2")
        if optimized is None:
            return None
        return optimized - plain, plain - optimized

    added: dict[str, dict] = collections.defaultdict(lambda: {"languages": set(), "readers": set(), "units": set()})
    lost: dict[str, set] = collections.defaultdict(set)
    read = collections.Counter()
    failed = collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for (language, reader, _argv, unit), result in zip(tasks, pool.map(one, tasks)):
            if result is None:
                failed[reader] += 1
                continue
            read[reader] += 1
            for name in result[0]:
                row = added[name]
                row["languages"].add(language)
                row["readers"].add(reader)
                row["units"].add((unit[1], unit[0]))
            for name in result[1]:
                lost[name].add(reader)
    with open(out / "names-optimized.tsv", "w", encoding="utf-8") as f:
        for name in sorted(added):
            row = added[name]
            shown = [(f"{p}+" if p else "") + (h or "(none)") for p, h in sorted(row["units"])[:3]]
            f.write(f"{name}\t{','.join(sorted(row['languages']))}\t{','.join(sorted(row['readers']))}\t{','.join(shown)}\n")
    with open(out / "names-optimized-lost.tsv", "w", encoding="utf-8") as f:
        for name in sorted(lost):
            f.write(f"{name}\t{','.join(sorted(lost[name]))}\n")
    with open(out / "optimized.log", "w", encoding="utf-8") as f:
        for reader in sorted(set(read) | set(failed)):
            f.write(f"{reader}\tread {read[reader]}\tnot read {failed[reader]}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
