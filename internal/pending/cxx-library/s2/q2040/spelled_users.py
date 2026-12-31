#!/usr/bin/env python3
"""The names with another spelling (record 0011 (6)) that a macro of a header of gcc or clang is written with.

    python3 spelled_users.py <src/backend/config_macros_measured.inc> <jobs> <names-spelled-used.tsv>

  For every header of the include directories (each alone, `-dM -E`), and every compiler and language of the
build, the replacement lists of the macros that a system header defines are read; a listed name that stands in another macro's list
is written out: name, the macros that hold it (at most five), one header."""
import concurrent.futures
import glob
import os
import re
import subprocess
import sys
from pathlib import Path

inc = Path(sys.argv[1]).read_text()
start = inc.index("kOtherSpellings[]")
spelled = set(re.findall(r'"(\w+)"', inc[start:inc.index("};", start)]))
jobs = int(sys.argv[2])

compilers = [("gcc-16", "c", "-std=gnu23", []), ("gcc-15", "c", "-std=gnu23", []), ("clang-21", "c", "-std=gnu23", []),
             ("g++-16", "c++", "-std=gnu++20", []), ("g++-15", "c++", "-std=gnu++20", []),
             ("clang++-21", "c++", "-std=gnu++20", []), ("clang++-21", "c++", "-std=gnu++20", ["-stdlib=libc++"])]


def include_dirs(cc, lang, extra):
    out = subprocess.run([cc, "-x", lang, *extra, "-E", "-v", "/dev/null"], capture_output=True, text=True, errors="replace")
    lines = out.stderr.split("\n")
    first = next(i for i, l in enumerate(lines) if l.startswith("#include <...>"))
    last = next(i for i, l in enumerate(lines) if l.startswith("End of search list"))
    return [os.path.realpath(l.strip()) for l in lines[first + 1:last]]


def headers_of(dirs, lang):
    names = set()
    for d in dirs:
        for pattern in ("*.h", "sys/*.h", "netinet/*.h", "arpa/*.h", "linux/*.h"):
            names.update(os.path.relpath(p, d) for p in glob.glob(os.path.join(d, pattern)))
        if lang == "c++" and ("c++" in d):
            names.update(n for n in os.listdir(d) if "." not in n and os.path.isfile(os.path.join(d, n)))
    return sorted(names)


MACRO = re.compile(r"^#define (\w+)(\([^)]*\))? (.*)$")
WORD = re.compile(r"[A-Za-z_]\w*")


def one(task):
    cc, lang, std, extra, header = task
    cmd = [cc, "-x", lang, std, *extra, "-dM", "-E", "-"]
    run = subprocess.run(cmd, input="#include <%s>\n" % header, capture_output=True, text=True, errors="replace", timeout=300)
    found = set()
    if run.returncode != 0:
        return found
    for line in run.stdout.split("\n"):
        m = MACRO.match(line)
        if not m:
            continue
        name, params, body = m.group(1), m.group(2) or "", m.group(3)
        body = re.sub(r'"(\\.|[^"\\])*"', "", body)
        taken = set(WORD.findall(params))
        for word in WORD.findall(body):
            if word in spelled and word != name and word not in taken:
                found.add((word, name, header, cc))
    return found


tasks = []
for cc, lang, std, extra in compilers:
    for header in headers_of(include_dirs(cc, lang, extra), lang):
        tasks.append((cc, lang, std, extra, header))
print("runs", len(tasks), flush=True)
users = {}
with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
    for found in pool.map(one, tasks):
        for word, name, header, cc in found:
            users.setdefault(word, {}).setdefault(name, (header, cc))
with open(sys.argv[3], "w") as out:
    for word in sorted(users):
        shown = sorted(users[word])[:5]
        out.write("%s\t%d\t%s\t%s %s\n" % (word, len(users[word]), " ".join(shown), *users[word][shown[0]]))
print("names used", len(users), "of", len(spelled))
