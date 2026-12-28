# test-mutator (third instance), report 4: job 1. DONE, uncommitted. Green on the final driver, 24 of 24 mutants killed.

**TWO KINDS OF WRONG PROGRAM STILL VERIFY with the final drivers** (neither fixed; both contrived):
1. **2143 (already logged):** a header that is a link to /dev/null. Also with NO -I (`#include "limits.h"`, limits.h -> /dev/null beside the program), also on
   frozen/c1. Cause: third_party/edg/src/host_envir.c `fopen_with_result` takes a regular file only; gcc and clang read the device as empty.
2. **NEW:** `g++ -I /usr/lib/llvm-21/lib/clang/21/include` (clang's own directory, on the driver's list, so left out of the third reading): under
   `--stdlib=libstdc++`, `#include <stdckdint.h>`, `#ifdef __STDCKDINT_H` return a[1]: q2140b-p says "verified", the g++ ASan binary overflows, clang++'s does not.
   Record 0011's "left out, as gcc and clang drop it" holds for clang only here. Program: s1/test-mutator/x2140/gd/w.cpp.
   My recommendation: state it under "Not closed" (nobody gives g++ clang's directory). Soundness/record text: yours.

## For the commit
- `scripts/test_run_tests.py`: class `UserHeaderPassedByTests` (41 methods, both modes), `import struct`, the `STDIN_ONLY_TAGS["user_header_passed_by"]`
  entry. No existing expected value changed. No part P edit.
- Commit 2129 **after part P**, or with the pin move: on the pinned vlibc (frozen/q2140b) 34 subtests of 6 methods fail, all because the shim is read from
  another place (second copy, shim by its path, copy of <cstdlib> before a copy of the shim). The builder's README says the same of the documented flags.

## What the class holds (wrong program with its real content, each with an accepted twin)
- Q1: F1 (curses/ncurses, `linux/..`, absolute, link, directory below), F2 (copy and link of drm/radeon_drm.h, copy of linux/input.h), F3, F5 (real header map),
  F9 (prover: out-of-bounds, twin verified), F10; two shims, include/ first (prover: the platform's header is read), the shim by its path (F4); irow.
- Q2: er, er2, er3, cfg, cfg2, a compiler's private directory (stdarg.h, gcc 15's real one). The builder's stdc-predef.h.
- Q3: N1 (é, newline, tab, DEL; `link/..` to é; the é project with a relative -I accepted), N2 (bind mount by bwrap; **skipped where bwrap is absent, macOS included**).
- Rules: byte-equal copy accepted, any other header of a platform name refused; -D passed on; report position; one error per run; behind other gates.
- /dev/null: a comment in the class names 2143; no test pins it.

## Runs (my share respected: 3 prover runs at most)
- `test-mutator/uh.py x2140/env-q2140b-p.sh UserHeaderPassedByTests RealTagCoverageTests TagCoverageTwinTests`: 49 OK, no skip (x2140/final.log).
- `run_tests.py --check-headers`: 15590/15590, 0 orphans. Source tree equals frozen/q2140b-p/src.diff at the mutant build.
- Mutants (`x2140/mut2.py`, `mut-run4.log`): comparison always equal; directories not moved; third failure taken for equal; refusals off (file, `=`, both);
  third reading annotated; opened files not compared (and bytes not compared); not reported; no -D; named directory kept; platform directory not dropped; identity by path;
  `..` not canonical; non-ASCII taken (name, canonical); stdarg.h, stdc-predef.h not refused, driver's directories refused too; no suffix list; no include walk
  (2); first -I only. All killed; the unchanged build passes.
- NOT run: the whole of test_run_tests.py, check.sh, run_tests.py's tests, macOS.

## Seen, not acted on
- A third reading that FAILS is reported where the compiler's error is, possibly in a system header: `inc/features.h` = `int x;` gives
  "bits/libc-header-start.h", line 74. Fails closed; against invariant 7 and the record's "the report stands in the program's own text".
- A program given by an absolute path below a non-ASCII directory ends in exit 3 (older, the builder's finding); my é test passes a relative one.
- The platform-directory test pins clang's behaviour (checked: clang++ -H reads libstdc++'s <stdckdint.h>); if you refuse clang's directory instead, it changes.

Counsel: 0 calls. No process of mine runs. Mutant binaries removed (mut2.py rebuilds them).
Job 2 (when resumed): part P's last vlibc (2144 to 2146), shim_fingerprint.py, its self-test, the 28 tests, kill.py, route2 and freestanding_shim, the
test_check_parts DEFAULT_COMMANDS line (your word given).
