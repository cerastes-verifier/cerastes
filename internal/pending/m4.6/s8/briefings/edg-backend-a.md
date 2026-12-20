# edg-backend-a (M4.6 session 8): Commit A's driver change, macOS `-D_FORTIFY_SOURCE=0`

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `edg-backend-a`: report `$S/edg-backend-a-report-<k>.md`,
state `$S/edg-backend-a-state.md`, scratch `$S/edg-backend-a/`. **Machine share: 1 verifier run; builds `-j 6`.** Your
files: `src/driver/verify_main.cpp` (and, only if step 2 says so, `src/driver/main.cpp`); nothing else.

**Why.** CI's macOS job is red: on macOS, Apple's `<_types.h>` defines `_FORTIFY_SOURCE` as 2 by default and
`<_string.h>` then (C only, `__GNUC__` defined) includes `<secure/_string.h>`, which turns a call of `memcpy`, `memset`,
`strcpy` into `__builtin___memcpy_chk(...)` and kin, refused as `call_without_contract`. Read session 7's diagnosis
`internal/pending/m4.6/s7/mac/edg-backend-mac-report-1.md` (all of it) and **record 0075 item 14 as amended this
session** (`internal/decisions/0075-chars-and-strings.md`, the paragraph "**macOS (amended in session 8 ...)**" and
P93 (b)'s row): that text is the rule; implement exactly it.

1. In `build_edg_command` (`src/driver/verify_main.cpp`, beside `"-D__CERASTES__=1"` at about line 492): on macOS only
   (`#if defined(__APPLE__)`, as `src/driver/silicon.cpp` already uses), the word `-D_FORTIFY_SOURCE=0` after
   `-D__CERASTES__=1` and before the user's options, with a comment on its own line citing record 0075 item 14
   (`<_types.h>`'s default 2, `<_string.h>`'s test). Linux and Windows/WSL get nothing.
2. Check `src/driver/main.cpp:47` (`define_cerastes`, the `cerastes-fe` path): say in your report which programs use that
   path (`scripts/cerastes-fe.sh`, the walker, the IL tests, anything that reaches `<string.h>` in C on macOS) and whether
   it needs the same word for the record's sentence ("the one function that builds the EDG command") to be true. Do not
   edit `main.cpp` without the orchestrator's word: report, and the orchestrator amends the record first if needed.
3. Build under the lock (`flock $W/build/m4.6/build.lock cmake --build $W/build/cmake -j 6`), freeze `cerastes`,
   `cerastes-fe`, `cerastes-vir-selftest` into `$S/frozen/a/` (sha256, a README written last).
4. Proofs on this Linux workstation (no Silicon needed): (a) `scripts/format.sh --check`; (b) `python3
   scripts/object_identity.py --before 07708f61` (the change is preprocessed away on Linux: every TU's objects and IR the
   same; if the tool cannot run against a base in this layout, say why and instead show `--cerastes_print_edg_command c23`
   and `c++20` of the frozen binary equal to `$S/frozen/base/`'s when that exists); (c) `grep -n FORTIFY` of the diff
   and the full diff in your report. The macOS effect is confirmed only by GitHub's macOS runner after a push; nothing
   here can run it.
Report 1 and hand back.
