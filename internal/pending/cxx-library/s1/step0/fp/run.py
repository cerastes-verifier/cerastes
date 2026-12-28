#!/usr/bin/env python3
"""Re-pointed by edg-backend-A (Step 0).  Readers: drv:<name> (a scratch driver), a compiler command, or
docker:<vl|vlx>:<compiler> (in the container).

Spike: a fingerprint of the global namespace and of the headers' guards after each way of including <stdlib.h>,
as each reader sees it (cerastes drivers with their vlibc; g++ and clang with only `-I <vlibc>/include`).
Bits: 1 abs(1L) is long; 2 div(1L,1L) is ldiv_t; 4 _GLIBCXX_STDLIB_H; 8 _GLIBCXX_CSTDLIB; 16 _STDLIB_H; 32 _LIBCPP_STDLIB_H;
64 abs(1LL) is long long.  The value is read from the error on `char (*fp)[F + 1] = 1;`."""
import re, subprocess, sys
from pathlib import Path
S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1")
A = S / "edg-backend-A"
D = A / "fp" / "work"
FORMS = {
    "cstdlib": ["<cstdlib>"], "stdlib.h": ["<stdlib.h>"], "vlibc/stdlib.h": ["<vlibc/stdlib.h>"],
    "cstdlib,stdlib.h": ["<cstdlib>", "<stdlib.h>"], "stdlib.h,cstdlib": ["<stdlib.h>", "<cstdlib>"],
    "vlibc/stdlib.h,cstdlib": ["<vlibc/stdlib.h>", "<cstdlib>"], "cstdlib,vlibc/stdlib.h": ["<cstdlib>", "<vlibc/stdlib.h>"],
    "string": ["<string>"], "algorithm": ["<algorithm>"], "cmath": ["<cmath>"], "cmath,cstdlib": ["<cmath>", "<cstdlib>"],
    "cstring": ["<cstring>"], "array": ["<array>"],
}
BODY = """#include <cerastes.h>
#ifdef _GLIBCXX_STDLIB_H
#define FP_A 4
#else
#define FP_A 0
#endif
#ifdef _GLIBCXX_CSTDLIB
#define FP_B 8
#else
#define FP_B 0
#endif
#ifdef _STDLIB_H
#define FP_C 16
#else
#define FP_C 0
#endif
#ifdef _LIBCPP_STDLIB_H
#define FP_D 32
#else
#define FP_D 0
#endif
#if FP_C
char (*fp)[(sizeof(abs(1L)) == sizeof(long)) + 2 * (sizeof(div(1L, 1L)) == sizeof(ldiv_t)) + 64 * (sizeof(abs(1LL)) == sizeof(long long)) + FP_A + FP_B + FP_C + FP_D + 1] = 1;
#else
char (*fp)[FP_A + FP_B + FP_C + FP_D + 1] = 1;
#endif
"""
READERS = sys.argv[1:]
def fingerprint(reader, src):
    if reader.startswith("drv:"):
        n = reader[4:]
        exe = S / "bin" / ("cerastes-" + n)
        if not exe.exists():
            exe = A / "b" / ("cerastes-" + n)
        cmd = ["nice", "-n", "19", str(exe), "verify", str(src), "--cerastes_verify_selftest=silicon_timeout"]
    elif reader.startswith("docker:"):
        _, vl, comp = reader.split(":", 2)
        subprocess.run(["docker", "cp", str(src), "cxxlib-s1-gcc14:/probe/fp/" + src.name], check=True, capture_output=True)
        cmd = ["docker", "exec", "-w", "/probe/fp", "cxxlib-s1-gcc14"] + comp.split() + ["-std=c++20", "-fsyntax-only", "-I", "/probe/inc", "-I", "/probe/" + vl, src.name]
    else:
        vl = str(S / ("vlibc-exact" if reader.startswith("x:") else "base-tree/third_party/vlibc") / "include")
        cmd = reader.split(":", 1)[1].split() + ["-std=c++20", "-fsyntax-only", "-I", str(S / "base-tree" / "include"), "-I", vl, str(src)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=D)
    text = r.stderr + r.stdout
    m = re.search(r"char \(\*\)\s*\[(\d+)\]", text)
    if m:
        return str(int(m.group(1)) - 1)
    first = next((l for l in text.splitlines() if "error" in l), "no error line")
    return "?? " + first[-70:]
names = [r.replace("docker:", "d:").replace(" --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/", "@") for r in READERS]
table = {}
for name, incs in FORMS.items():
    src = D / ("fp_" + name.replace("/", "_").replace(",", "+").replace(".", "_") + ".cpp")
    src.write_text("".join(f"#include {i}\n" for i in incs) + BODY)
    table[name] = [fingerprint(r, src) for r in READERS]
print("\t".join(["form"] + names))
for name, row in table.items():
    print("\t".join([name] + row), flush=True)
