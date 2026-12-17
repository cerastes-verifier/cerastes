# vlibc-owner-2 report 2 (M4.6 session 3), 2026-12-16: the `src/string.c` header check; vlibc's CI pin

**Outcome.** (1) `scripts/check_vlibc_headers.sh` now also compiles `src/string.c` as an ordinary file; against the clone at
`3e4d20f`: 9 compilations, no diagnostics. (2) The clone at `3e4d20f` compiles and passes against `<cerastes.h>` at the CI pin
`9255b931` with no diagnostic. The clone's `include/` is still `fd179cd`'s [R: `git diff --stat fd179cd -- include` empty]; `main` not touched.

## 1. check_vlibc_headers.sh (m4.6 worktree `scripts/check_vlibc_headers.sh`, uncommitted)

After the header loop, inside the mode loop and for `c23` only (libvlibc is C), when `$CERASTES_VLIBC_DIR/src/string.c` exists: the same
`$CERASTES_FE` arguments (the driver's `--cerastes_print_edg_command c23`, vlibc directories as plain `-I`) compile it; any output or non-zero
exit is a FAIL counted with the headers. The header comment and the final message ("... vlibc's headers and src/string.c as non-system
files") say so. The pinned `third_party/vlibc` (`1636715`) has no `src/string.c`, so in the m4.6 worktree the block is skipped (4 compilations,
no diagnostics, as before) [R].
- Run in the `m4.6-vlibc` worktree (script copied in; its `CERASTES_VLIBC_DIR` is the clone, at `3e4d20f`; its build is the v1 build):
  `check_vlibc_headers.sh: 9 compilations of vlibc's headers and src/string.c as non-system files: no diagnostics` [R].
  The ordinary configuration does not refuse the `vlibc_` definitions (the reserved-name rule belongs to verify mode), so this passes today; the
  annotations are read and placed.
- **Test of the check.** The script has no test in `scripts/test_vlibc_contracts.py` (that file tests `vlibc_contracts.py` only; the shell script
  is run by `scripts/check.sh` line 81, and nothing else tests it). A manual twin, [R]: a scratch copy of the script pointed at a copy of
  `string.c` whose `memcpy` loop is `if (i < __n)` instead of `while (i < __n)` (the invariant then sits before no iteration statement) fails:
  `error #3605: attribute "cerastes::invariant" requires an iteration statement` (and for `decreases`), exit 2, "1 of 9 compilations had
  diagnostics". The scratch copy is not kept in the tree. I added no automated twin: a Python self-test of a shell script that needs the built
  front end and a vlibc tree would be a new harness; say if you want one (it would run the script with `CERASTES_VLIBC_DIR` of a scratch tree, which
  `build/env.sh` overrides, so it needs a hook in the script).

## 2. vlibc's CI pin

`CERASTES_COMMIT: 9255b931bb4ee81f34173e807bbc6496a1fccced` (`.github/workflows/ci.yml:32`; "S6: status, handoff ...", 2026-11-04) [R].
`git archive 9255b931 include` into `build/m4.6/s3/vlibc-owner-2/pin/include` (only `cerastes.h`). Against it, clone `3e4d20f`:
- the nine header forms, gcc-16 and clang-21, C23 and C++20, `-Wall -Wextra -Werror`, `-O0`/`-O2`, with and without `-D_FORTIFY_SOURCE=3`:
  36 compilations, 0 failed (twice) [R];
- `src/string.c`: C23 with gcc-16 and clang-21 at `-O0`/`-O2` and C++20 (`-x c++`) with g++-16 and clang++-21 (libc++): 6 of 6 compile, no
  diagnostic [R];
- vlibc's own configuration, Debug gcc-16 and clang-21/libc++ with `VLIBC_CERASTES_INCLUDE_DIR` = that include, full build and ctest: 108/108
  each, no warning in either build log [R].
**Finding (a name newer than the pin, harmless to CI).** The pin's `cerastes.h` has the macros `CERASTES_PURE`, `CERASTES_MUST_INIT`,
`CERASTES_INVARIANT`, `CERASTES_DECREASES`, `CERASTES_REQUIRES`, `CERASTES_ENSURES` (grep counts 4, 3, 2, 2, 2, 2) but **none** of the
specification functions the new header and `string.c` name: `cerastes_forall`, `cerastes_strlen`, `cerastes_string`, `cerastes_reads_range`,
`cerastes_owns_range` (grep count 0 each) [R: grep of `pin/include/cerastes.h`]. They are written only inside `CERASTES_REQUIRES`,
`CERASTES_ENSURES`, `CERASTES_INVARIANT` and `CERASTES_DECREASES`, which expand to nothing with an ordinary compiler, so every compile and test above
passes without them; CI stays green. It stays so only while those names appear nowhere outside those macros (they do not in the header or in `string.c`) and
nothing in vlibc's tests calls them. The pin is behind the cerastes tree by this much; moving `CERASTES_COMMIT` is not needed for green.
Not run: the macOS leg of CI (no machine here). vlibc's CI also runs the
asan/tsan configurations; here they ran against the current worktree include (report 1: 108/108 each), not against the pin.

No process of mine is running. Files: m4.6 worktree `scripts/check_vlibc_headers.sh`; scratch `build/m4.6/s3/vlibc-owner-2/{pin,hc2,pinb-*,twin}`.
