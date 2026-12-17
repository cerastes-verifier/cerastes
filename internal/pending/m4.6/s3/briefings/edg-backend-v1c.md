# edg-backend-v1c, M4.6 session 3: Audit V1's fix round (B1, S1, S4)

Read first: `build/m4.6/s3/briefings/common.md`; **Audit V1's report** `build/m4.6/s3/auditor-v1/report.md` (B1, S1, S4,
the notes; its probe programs are in `build/m4.6/s3/auditor-v1/p/`, outputs in `out/`); the V1 design and build
reports `build/m4.6/s3/part-v1-encoder.md`, `build/m4.6/s3/edg-backend-v1b-report-1.md` and state file
`build/m4.6/s3/edg-backend-v1b-state.md` (read only; start `build/m4.6/s3/edg-backend-v1c-state.md`); record 0075 items
12 to 14. **Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. You hold `encode.cpp`. Role name: `edg-backend-v1c`. Machine share: 1; builds `-j 8`. The
597 lift's code in the tree is committed soon from its own snapshot: do not touch its lines.

1. **B1 (blocking), fix (b), the record's rule:** `restrict` is counted only from a declaration positioned in a system
   header or a library file (the platform's `<string.h>`, vlibc's shim); a `restrict` that a declaration in a
   verified (program-written) file gives keeps decision 0064 item 19's refusal, in C and C++ (the auditor's a13, a14,
   a15, a20, a21, c15 become refused: say with which text). Positive identification of "system header or library
   file" (the same test the code uses elsewhere for library files: name it).
2. **S1, by identity:** in a contract written in a library file (and a helper's contract and body there), every
   routine named must be a cerastes specification routine by identity (the entity `<cerastes.h>` declares, not a
   name) or a routine declared in a library file; anything else is refused (`annotation_reserved_library`, a text
   that names the routine). **First**, before the fix, probe the baseline `build/m4.6/s3/base/bin/` (pushed `main`'s
   source): does a program's own C++ overload of a `cerastes_` specification name (`cerastes_owns_block`,
   `cerastes_owns_vlibc_block`, …), declared before `#include <cstdlib>`, get through `<stdlib.h>`'s allocation
   contracts and change what a trusted contract means (the auditor's g-series for `<cstring>`, redone for
   `<cstdlib>`)? Report that result to the orchestrator **by message at once** (it decides whether the owner hears of an
   exposure in pushed `main`). Tests the fix must turn into refusals: the auditor's g02, g06, g08, g13.
3. **S4:** correct `internal/il-inventory.md` and `internal/encoding.md` where they say glibc declares `memset` with
   `__restrict` (it does not: `/usr/include/string.h:65`), and cite committed files, not uncommitted dumps.
4. Build in this worktree (`flock`), then `rsync -a --delete src/ include/ scripts/` into `.claude/worktrees/m4.6-vlibc`
   and build there; probe (regeneration hook) the auditor's B1 and S1 programs and V1's tests under `tests/vlibc/`
   (every accepted file still accepted, every pin as before); `scripts/format.sh --check`; freeze both builds to
   `build/m4.6/s3/frozen/v1c/` and `frozen/v1c-vlibc/` (README written last). Report
   `build/m4.6/s3/edg-backend-v1c-report-1.md` and hand back. Do not run `run_tests.py`.
