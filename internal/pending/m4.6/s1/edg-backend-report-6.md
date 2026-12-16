# edg-backend report 6: Commit R's should-fix 1 (the auditor) done and proved against the base (R2)

Outcome [R]: five lines of `src/backend/encode.cpp` reworded on top of R (814, 1215, 1216, 1229, 16947), string and comment only; still 40707 lines; `scripts/format.sh --check` exits 0 (126 files conform). Frozen R2 binaries in `build/m4.6/s1/frozen/r2/bin/` (`cerastes` sha256 be9314ab...). Rejections record identical to the base; rej-out differs from the base in R's 24 files / 40 lines plus 5 more files / 9 more lines (the messages of this fix); Viper byte-identical (10738 of 10738 `.vpr` and `.map`); VIR self-test 0 problems and identical. The fix alone: `build/m4.6/s1/commit-r/encode-R2.diff` (against `edg-backend/encode.cpp.post-R`, the R state).

## The lines (clang-format forced the shorter wording at 814 and 1229: with the long text it moved `r.name +=` onto its own line, a changed layout)
- 814 and 1229 (messages): "(a `const` array of integers or characters: M4.6; any other: S15, decision 0059 item 2)" and "... decision 0063 item 2)". Replaces "(a `const` array: const objects come with M4.6, ...)".
- 1215-1216 (comment): "A `const` array of integers or characters is M4.6's (any other: S15) and is tested before the array rules, so its message names both homes; ...".
- 16947 (message): "(a `const` array of integers or characters: M4.6; any other `const` array or `const` object: S15, decision 0041 item 2)" (the longer wording fits there: the call already sits on its own line).

## Proof (frozen R2 binaries; `-j 4`, one runner at a time)
| Step | Result |
|---|---|
| build `flock build/m4.6/build.lock cmake --build build/cmake -j 8` | exit 0 (`edg-backend/buildR2.log`) |
| `rejections.py ... --base base/rejections.txt --bin-dir frozen/r2/bin -j 4` | exit 0; 3937 runs, 6048 lines, "identical to base" |
| `rejtexts.py commit-r2/rej-out frozen/r2/bin -j 4`, diffed with `edg-backend/rejdiff.py` (ignores line 1, the command) | 3937 runs, all exit 2. Against the base: 29 files differ, 49 lines (`commit-r2/rej-diff.txt`) = R's 24 files / 40 lines + 5 files / 9 lines. Against R's rej-out: 9 files, 13 lines (`commit-r2/rej-diff-vs-r.txt`): the 4 `static const` lines R already changed (4 files), plus the 9 new ones below |
| `regen_vpr.py --out commit-r2/vpr --cerastes frozen/r2/bin/cerastes -j 4`; `vprdiff.py base/vpr commit-r2/vpr` | exit 0, 0; expected 10738, written 10738, missing 0 (130 s); "10738 identical, 0 differences"; `diff -rq` also finds only `MANIFEST` (its run-id line, a timestamp) and `.regen.lock` differing, so the `.map` files are identical too |
| VIR self-test `frozen/r2/bin/cerastes-vir-selftest commit-r2/selftest` | exit 0; "4441 lowering cases written, 1162 rejection cases checked, 0 problems"; `diff -rq base/selftest commit-r2/selftest`: 0 |
| `scripts/format.sh --check` | exit 0 |

The 9 new rej-out lines (tag `cerastes-unsupported_type`, old text "(a `const` array: const objects come with M4.6, decision 0059 item 2)" -> new "(a `const` array of integers or characters: M4.6; any other: S15, decision 0059 item 2)"; both C23 and C++20 unless noted):
- `tests/memory/negative/array_rows_reject_const.c` lines 12, 17, 22 (`const int (*)[3]`, `const row *`: 3 lines in each of 2 modes = 6 lines in 2 files);
- `tests/memory/negative/array_reject_const_array.c` (the `const int [3]` local, decision 0059 item 2 text; 1 line in each mode = 2 lines);
- `tests/memory/negative/global_array_reject_qualifiers.c` line 11, C23 only (the global `const int [3]`, decision 0063 item 2 text: 1 line).
(The `static const` local lines of `static_local_const.c` and `reject_struct_static_const_local.c` carry the 16947 text; their old text was R's.)

## Point for the orchestrator [I]
The row-parameter case (`const int (*a)[3]`, ruling 352; `array_rows_reject_const.c` lines 12, 17, 22) now prints "(a `const` array of integers or characters: M4.6; any other: S15, ...)": the row there IS a `const` array of integers, so the text says M4.6 for a form whose home is S15 by the auditor's reading and the table (a qualified row parameter). The message cannot tell the cases apart (the site is one rule at array_vtype); distinguishing needs a code change (a flag from row_pointer_vtype), which this string-only commit cannot make. If that matters, the options are a row-specific text at the row site (a code token change, so not Commit R's) or accepting the message as it stands.

## State
No process of mine running (checked python tools, java, cerastes). Scratch added: `commit-r2/` (rejections, rej-out, vpr, selftest, logs, diffs), `frozen/r2/`, `edg-backend/{buildR2.log,encode.cpp.post-R}`. Not committed; no file but `src/backend/encode.cpp` edited. Waiting (Part A is not started).
