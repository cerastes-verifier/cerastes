# test-mutator-g6 report 4 (pp_system_abs_path.c, g7)

**Outcome: fixed and green on g7 [R: build/cerastes sha 4372e6a574f4 = frozen/g7].**
- tests/annotations/negative/pp_system_abs_path.c: `#include "/usr/include/sys/cdefs.h"` -> `#include "/usr/include/x86_64-linux-gnu/sys/cdefs.h"` (Ubuntu libc6-dev's real file, present here [R: ls]). The `// Pins:` line (one line, so no line moves; expects stay L15, L18) now says "by its real path" and adds: x86-64 Linux's multiarch path; the first form existed only through a local symlink of the owner's workstation, not in ubuntu 26.04's container. `platform: linux` stays (the multiarch directory is also arch-specific: an aarch64 Linux CI profile would need `aarch64-linux-gnu`; not a profile today, [I]).
- `run_tests.py` on the file: 10 passed (both modes, native-ok clang and GCC); `--check-headers`: 8992 of 8992 ok, 1 skipped, 0 orphans.
- Nothing committed; no process of mine running.
