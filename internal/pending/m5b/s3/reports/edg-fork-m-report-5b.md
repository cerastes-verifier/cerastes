# edg-fork-m-2, report 5b (2026-12-24 05:25Z): Run T, the recordings (not committed), the measure, bug 0033

## Outcome
**Run T3 at `26e955d4da` (six suites, `edg_x86_64` and `_cp`) shows run J's differences, the one named mismatch
(`GH-spec-only-inst` case 7) and the missing recordings of the new tests; nothing else** [R]. With the new recordings in
place, `changes` shows **only case 7** in both configurations [R: run V1]. **Nothing is committed**; `cerastes-m5b` is
still `26e955d4da`.

**Before the recordings commit, one defect of two of this session's tests (lane C's) needs your answer:** EDG's harness
ignores their `//match_regex:` line, because it stands after the description comment (the header block ends at the first
line that is not a directive). `tools/sft2.py` reads it, so it passed here.
- `GH-pp-events-attributes-own-text.sft.cpp` and `-c.sft.c`: under `edgy` they check only the recording.
- **Recommend:** move the line into the header and add `//require:DO_IL_LOWERING 1` (the generating back end lists
  the events twice), both in place of blank comment lines, so line numbers stay; its own commit; then drop the two
  `edg_x86_64_cp.1.1.txt` recordings. Patch: `$S/m/recordings/own-text-header-fix.patch`; tried in the suite tree [R: run
  X1]: `edg_x86_64` passes with the regex read, `_cp` is `REQUIREMENTS NOT MET` (two lines for its `changes.log`).
- **The same in existing tests of earlier sessions** (not touched): 13 ignored lines in 11 files, `GH-pp-events-attributes*`
  (`-c`, `-ms`, `-ok`, `-scan`, the plain one) and `GH-spec-only-alone*` (`-c`, `-ms`, plain). Their recordings pin the
  output, so they are not vacuous. Fixing them changes recordings of existing tests: the owner's, or a later session.

## Run T3 [R: `$S/m/edg-suites/runs/T3`, `cmp.txt`]
- 14 jobs, about 17 minutes (04:59Z to 05:16Z), load at most 22.
- `edg_x86_64`: J's six; `_cp`: J's five (the two lines session 2 removed stay gone). Their outputs equal run J's in all
  12 cases (`boxcmp.py`).
- `GH-spec-only-inst` 7: `PASS--OUTPUT MISMATCH` in both.
- 76 cases per configuration `PASS--NO PREVIOUS OUTPUT`: the 17 new files, all cases, none `REQUIREMENTS NOT MET`.
- GH tests: x64 246 with an archive, 1579 cases, 1502 `PASS`; `_cp` 217, 1387, 1310 [R: `boxgh.py`].

## The recordings (made, not committed)
- `edgy -W` on the 17 new files only (run RW): **144 files** in their `.rto` directories, two of them
  `edg_x86_64_cp.1.1.txt` (the own-text pair). Saved: `$S/m/recordings/rw-26e955d4da.tar.gz`; they also sit untracked in
  `$S/m/edg-suites/tree`.
- `-W` re-sorted 27 lines of `edg_x86_64_cp/changes.log` (same lines as a set): reverted.
- After your answers: unpack into `m5b-fork`, commit, `changes` once more at the final tip.

## The measure of the new tests [R: `$S/m/edg-suites/runs/M-*`, `measure.txt`; here, in the same image]
| configuration (and its `_cp`) | the 17 new files (76 cases) |
|---|---|
| `edg_x86_32`, `edg_macos_like`, `edg_windows_like`, `edg_variants` | 76 `PASS` |
| `edg_legacy` | 66 `PASS`, 10 not: 4 internal errors, 3 `fp` refused, 2 `fn` with a second error, 1 output |

- **No refusal is missing** in any of them.
- The 4 internal errors (`missing default rescan info`) are **not the fork's**: `m/base-bin` (before lane O) with `--sun`
  has them on the same cases, and unmodified upstream with `--sun` has them on two of the programs with the spec-only code
  removed. The same assertion is upstream's under `--microsoft`. Not chased; named in 0033's last lines. cerastes: no Sun mode.
- The wrap tests in 32-bit: `GH-pp-wrap` passes, line 68 of `GH-pp-wrap-c` is reported (the shift fix). Still not met, as
  in the measure before the fix: `-wrap-c` (4), `-wrap-ok` (4), `-wrap-embed` (2), for want of `__int128`. One line is
  silent there, `9223372036854775808 + 1 > 0` (line 91): without `__int128` the literal is unsigned, so nothing wraps.

## Bug 0033: upstream's, written, not committed
`$W/internal/edg_bugs/0033-rescanned-requires-expression-sees-later-declared-overloads.md` [R on `6c9d69db9f`]: with two
or more functions at the definition, a requires-expression (also in a concept, or a class template's static member)
finds one declared after the template; clang and g++ do not. One function: right. It binds M5 (said in its last
section). **The README's index row is not added** (not a file of mine).

## Left
- No process and no container of mine is running. `docker system df`: the one image (4.387 GB), 0 containers.
- Kept: `m/edg-suites/` (tree, runs P1, T3, RW, V1, X1, M-*), `m/tip1-bin`, `m/base-bin`, `m/upstream0033/` (source and
  build). Removed: `m/bisect`.
- Not run: clang4 (nothing of ours since the small reads before 05:00Z); a documentation build.

## Correction and follow-up
- The count above for existing tests is wrong: **11 ignored lines in 8 files** (13 lines in 10 files included the two
  own-text tests). Names in `m/upstream-section.md`.
- The header fix is committed: `d1357ec5e7` on `cerastes-m5b` (both tests pass with `tools/sft2.py`, `cpfe` and `cpfe-cp`;
  line counts unchanged). Recordings saved in `m/recordings/rw-26e955d4da.tar.gz` are stale from here on.
