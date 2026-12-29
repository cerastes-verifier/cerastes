"""Shared setup of the measurement of question 2040: the readers, the headers, the units.

A READER is one preprocessor/compiler setting.  "fe.*" readers are the pin's front end with exactly the arguments that
`cerastes --cerastes_print_edg_command` prints (so vlibc's directories are in), without the user's `-D__CERASTES__=1`
(cerastes-fe adds it itself).  A UNIT is (header, prefix): `#include <prefix>` (or none) then `#include <header>`;
("", "") is the empty translation unit (the predefined macros)."""
import os, re, subprocess, sys
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2")
B = S / "base-wt"
ME = S / "il-analyst-2"
WORK = ME / "work"
env = dict(re.findall(r'^export (\w+)="(.*)"$', (B / "build/env.sh").read_text(), re.M))
ENV = {**os.environ, **env, "NOCOLOR": "1", "LC_ALL": "C", "TMPDIR": str(S / "il-analyst-2/work/tmp")}


def fe_args(mode, lib=None):
    cmd = [env["CERASTES_VERIFY"], "--cerastes_print_edg_command", mode] + ([f"--stdlib={lib}"] if lib else [])
    r = subprocess.run(cmd, capture_output=True, text=True, env=ENV, check=True)
    return [env["CERASTES_FE"]] + [a for a in r.stdout.split("\n") if a and a != "-D__CERASTES__=1"]


def readers(opt=()):
    """name -> (language, family, argv without the source file)"""
    o = list(opt)
    return {
        "fe.c": ("c", "fe", fe_args("c23")),
        "gcc16.c": ("c", "cc", ["gcc-16", "-std=c23", *o]),
        "gcc15.c": ("c", "cc", ["gcc-15", "-std=c23", *o]),
        "clang.c": ("c", "cc", ["clang-21", "-std=c23", *o]),
        "fe.s16": ("cpp", "fe", fe_args("c++20", "libstdc++-16")),
        "fe.s15": ("cpp", "fe", fe_args("c++20", "libstdc++-15")),
        "fe.libcxx": ("cpp", "fe", fe_args("c++20", "libc++")),
        "gxx.s16": ("cpp", "cc", ["g++-16", "-std=c++20", *o]),
        "gxx.s15": ("cpp", "cc", ["g++-15", "-std=c++20", *o]),
        "clang.s16": ("cpp", "cc", ["clang++-21", "--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/16", "-std=c++20", *o]),
        "clang.s15": ("cpp", "cc", ["clang++-21", "--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15", "-std=c++20", *o]),
        "clang.libcxx": ("cpp", "cc", ["clang++-21", "-stdlib=libc++", "-std=c++20", *o]),
    }


# (front-end reader, compiler reader): each compiler against the front end over the library that compiler's build links
PAIRS = [("fe.c", "gcc16.c"), ("fe.c", "gcc15.c"), ("fe.c", "clang.c"),
         ("fe.s16", "gxx.s16"), ("fe.s16", "clang.s16"), ("fe.s15", "gxx.s15"), ("fe.s15", "clang.s15"),
         ("fe.libcxx", "clang.libcxx")]
PREFIXES = ["", "stdlib.h", "string.h", "stddef.h"]

COMPILER_DIRS = ["/usr/lib/llvm-21/lib/clang/21/include", "/usr/lib/gcc/x86_64-linux-gnu/16/include",
                 "/usr/lib/gcc/x86_64-linux-gnu/15/include"]
CXX_DIRS = ["/usr/include/c++/16", "/usr/include/c++/16/backward", "/usr/include/c++/15", "/usr/include/c++/15/backward",
            "/usr/lib/llvm-21/include/c++/v1"]


def walk(d, skip):
    for root, dirs, files in os.walk(d):
        rel = os.path.relpath(root, d)
        dirs[:] = sorted(x for x in dirs if not skip(x, rel))
        for f in sorted(files):
            yield f if rel == "." else f"{rel}/{f}"


def is_header_name(f):
    b = f.rsplit("/", 1)[-1]
    return (b.endswith(".h") or b.endswith(".hpp") or "." not in b) and not b.startswith("__config")


def compiler_headers():
    out = set()
    for d in COMPILER_DIRS:
        out |= {f for f in walk(d, lambda x, rel: False) if is_header_name(f) and f != "module.modulemap"}
    return sorted(out)


def libc_headers():
    out = set()
    for pkg in ("libc6-dev", "libcrypt-dev"):
        for line in subprocess.run(["dpkg", "-L", pkg], capture_output=True, text=True, check=True).stdout.split("\n"):
            if not line.endswith(".h"):
                continue
            for top in ("/usr/include/x86_64-linux-gnu/", "/usr/include/"):
                if line.startswith(top):
                    rel = line[len(top):]
                    if not rel.startswith("bits/") and not rel.startswith("gnu/stubs"):
                        out.add(rel)
                    break
    return sorted(out)


def cxx_headers():
    out = set()
    for d in CXX_DIRS:
        out |= {f for f in walk(d, lambda x, rel: x == "bits" or x.startswith("__")) if is_header_name(f)
                and not f.endswith(".tcc") and not f.rsplit("/", 1)[-1].startswith("__")}
    return sorted(out)


def units(lang):
    hs = sorted(set(compiler_headers()) | set(libc_headers()) | (set(cxx_headers()) if lang == "cpp" else set()))
    out = [("", "")] + [("", p) for p in PREFIXES if p]
    for h in hs:
        for p in PREFIXES:
            if p != h:
                out.append((h, p))
    return out


def unit_text(u):
    h, p = u
    return (f"#include <{p}>\n" if p else "") + (f"#include <{h}>\n" if h else "")


def unit_file(lang, u, kind="u"):
    h, p = u
    name = f"{kind}-{(p or 'none').replace('/', '_')}-{(h or 'none').replace('/', '_')}.{'c' if lang == 'c' else 'cpp'}"
    return WORK / "src" / name


def run(argv, timeout=900):
    return subprocess.run(["nice", "-n", "10", *argv], cwd=WORK, env=ENV, capture_output=True, text=True,
                          errors="replace", timeout=timeout)


def first_error(text):
    for line in text.split("\n"):
        if "error" in line:
            return line[:240]
    return text[:240].replace("\n", " | ")
