# edg-backend-c2 report 1 (M4.6 session 6): Part C2 frozen, outputs produced

**Outcome.** All four steps done; `c2/ALL_DONE` and `c2/REGEN_DONE` written; `frozen/c2/README` written last. No STOP.
The only lint refusals are the expected ones: 50 of the 52 `ro_*` self-test files and 198 vpr files, every one of a
`const_array_*` test. No non-`ro_*` self-test file and no non-`const_array_*` vpr is refused. Self-test 0 problems.
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s6

## 1 Freeze [R: frozen/c2/README, commands below]
- `src` tree via temporary index: `73ad289ec77185177d7923967d30dbee3c3f1d86` (matches, checked before the build). include `3f01eb41...`, scripts `b1fac6e6...` at freeze time (`850fd2ab...` at close: the lint owner edits scripts/ concurrently; no binary depends on it).
- Build `flock build/m4.6/build.lock cmake --build build/cmake -j 8 --target cerastes cerastes-fe cerastes-vir-selftest` (-Werror, 0 warnings, 16:13:08Z to 16:14:21Z); `scripts/format.sh --check`: 134 files conform.
- sha256: cerastes `9383dac58119cde8...03d8dd`, cerastes-fe `4e846f0245883fd2...`, cerastes-vir-selftest `06b3e41d8cab26d7...` (the first two are byte-identical to session 5's frozen/c2c; the self-test differs by fix5's case). Full sums in `frozen/c2/README`.
- `frozen/c2/`: cerastes, cerastes-fe, cerastes-vir-selftest, `cerastes-fe.sh` (scripts/cerastes-fe.sh with ROOT = the worktree and `exec` of the frozen cerastes-fe; the `--bin-dir` of rejections.py needs it), `env.sh` (CERASTES_VERIFY, CERASTES_FE, CERASTES_VIR_SELFTEST; source after build/env.sh), README. Smoke: the wrapper ran the frozen front end; `frozen/c2/cerastes verify` verified a trivial C file.

## 2 VIR self-test [R: c2/st.log, c2/st-lint.log]
- `frozen/c2/cerastes-vir-selftest $S/c2/st`: **4588 lowering cases, 1276 rejection cases, 0 problems** (15 s). 4588 `.vpr` in `c2/st/`.
- Lint `CERASTES_JOBS=1 python3 scripts/lint_viper.py c2/st/*.vpr`: **686 problems in 4588 files** (4 m 54 s). **50 of the 52 `ro_*` files refused; no non-`ro_*` file refused** (the 50 and their first refusal: `c2/st-refused-first.txt`, columns file, count, first line, rule). Not refused: `ro_lit_lend_conflict`, `ro_lit_lend_distinct`.
- Every one of the 50 files' first refusal is the same, at the read-only global's row group in `program_start`: "the row group of an array global in `program_start` (decision 0063 item 9): the first row is not `acc(loc(GB_g(), k).v_t)` of a declared field `v_t`" (lines 33 to 73 by file; e.g. ro_call_after_keep.vpr:35). Four rules in all (counts over the 686): 50 row-group rule above; 308 "`forall` outside the shapes of decision 0059 ... `GB_K__0` is not an array global (no row group of it in `program_start`)"; 164 "a quantified `assert` that is not a marked range row of decision 0059 item 7" (the read-share `acc(..., write / 2)` rows); 164 "the map entry ...vpr.map:N carries the expected reason `insufficient.permission` but its line is not an `assert` of decision 0059 item 7's shape".

## 3 Regeneration [R: c2/regen.out, c2/vpr-lint.log]
- `scripts/regen_vpr.py --out $S/c2/vpr --cerastes frozen/c2/cerastes -j 3`: "files expected 11848, written 11848, missing 0 (484 s at -j 3)", exit 0. In `c2/vpr/`: 11848 `.vpr` + 11848 `.map` + MANIFEST (find count 23698 files). Nothing stray at the worktree root.
- Lint (`CERASTES_JOBS=1`, 11848 vpr, 2873 s while other runs shared the machine): **3418 problems in 11848 files, exit 1: 198 files refused**, list with first refusal in `c2/vpr-refused-first.txt`; rules: 1452 `forall` outside 0059 shapes, 884 quantified-assert, 884 map-entry, 198 row-group (same four rules as in the self-test).
- All 198 are `tests/memory/**/const_array_*` (102 distinct tests; both modes mostly). **No file of any other test is refused.** The 18 const_array vpr files NOT refused are the 9 local-array tests (no read-only global): const_array_local, _local_dynamic, _local_index, _local_range, negative/const_array_fold_wrong_local, _local_dynamic_wrong, _local_index_wrong, _local_range_wrong, _local_wrong.
- Lint-script version caveat [R: mtime]: `scripts/lint_viper.py` was edited by the lint owner at 16:50:27Z; my self-test lint ran at 16:15Z and the vpr lint started 16:30Z (python had loaded the file by then), so both ran the version in the tree before 16:50Z, not necessarily today's.

## 4 Rejections [R: c2/rejections.out, c2/rejtexts.out]
- `scripts/rejections.py c2/rejections.txt --bin-dir frozen/c2 -j 2` (352 s): 4503 runs, **6637 lines**, **0 MISMATCH**, exit 0 (1093 scalar, 2439 memory, 162 vlibc, 519 annotations negative, 290 front-end).
- `rejtexts.py c2/rej-out frozen/c2 -j 2` (443 s): "4503 runs [2]" (every run exit status 2), 4503 files in `c2/rej-out/`, exit 0.
- Counts exceed session 5's c2c (4496 runs, 6630 lines; regen 11812) by 7 runs, 7 lines and 36 files: the tree now holds untracked tests from other session-6 agents (`lit_*`, `verifast/{memcmp,memcpy,strlen}.c`, `viper-smoke/memory/s61_b_table*`); I did not compare with the base or c2c (edg-backend-base does).

## State
Files: all under `S/c2/`, `S/frozen/c2/`, this report, `S/edg-backend-c2-state.md`, `S/edg-backend-c2/` (t.index, probe h.c). Edited nothing in src/tests/scripts/internal. Processes: none of mine left (checked `ps`; the cerastes/lint processes still visible belong to other agents). Concurrent run share: my lint JVM-free Python plus regen -j 3 never overlapped; rejections -j 2 overlapped the vpr lint (3 total).
