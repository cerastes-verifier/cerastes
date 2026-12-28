#!/usr/bin/env python3
"""Spike: a fingerprint of the global namespace and of the headers' guards after each way of including <stdlib.h>,
as each reader sees it (cerastes drivers with their vlibc; g++ and clang with only `-I <vlibc>/include`).
Bits: 1 abs(1L) is long; 2 div(1L,1L) is ldiv_t; 4 _GLIBCXX_STDLIB_H; 8 _GLIBCXX_CSTDLIB; 16 _STDLIB_H; 32 _LIBCPP_STDLIB_H;
64 abs(1LL) is long long.  The value is read from the error on `char (*fp)[F + 1] = 1;`."""
import re, subprocess, sys
from pathlib import Path
S = Path("/tmp/claude-1000/s/094487129815/scratchpad")
D = S / "s3" / "fp"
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
    if reader.startswith("c3"):
        cmd = ["nice", "-n", "19", str(S / "bin" / reader), "verify", str(src), "--cerastes_verify_selftest=silicon_timeout"]
    else:
        vl = "vlibc-h" if "@h" in reader else "tree3/third_party/vlibc"
        cmd = reader.split("@")[0].split() + ["-std=c++20", "-fsyntax-only", "-I", str(S / "tree3" / "include"), "-I", str(S / vl / "include"), str(src)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=D)
    text = r.stderr + r.stdout
    m = re.search(r"char \(\*\)\s*\[(\d+)\]", text)
    if m:
        return str(int(m.group(1)) - 1)
    first = next((l for l in text.splitlines() if "error" in l), "no error line")
    return "?? " + first[-70:]
print("form".ljust(26) + "".join(r.ljust(22)[:22] for r in READERS))
for name, incs in FORMS.items():
    src = D / ("fp_" + name.replace("/", "_").replace(",", "+").replace(".", "_") + ".cpp")
    src.write_text("".join(f"#include {i}\n" for i in incs) + BODY)
    print(name.ljust(26) + "".join(fingerprint(r, src).ljust(22)[:22] for r in READERS), flush=True)
