# test-mutator report 21 (instance 4, Task 2): the preflight row's three further items, 2026-12-03

All three items passed. Nothing failed; no worktree file changed. Lane work at f9774f1bc3ffe84befa04acac3136a4751d9ca74,
`git status --short` empty after the runs. Window table (32 jobs); one script, run once, 00:15 to 00:22 UTC (total 391 s):
build/m4.5e2/preflight/task2.sh (lane copy build/e2-c4-task2.sh; not run again). Log: build/m4.5e2/preflight/task2.log;
vprdiff output: task2-vprdiff.txt; new-entry list: task2-newentries.txt. Baselines named by edg-backend report 15 all existed in
the lane (build/e2-jb2-regen, e2-jb2-rej.txt; the old e2-jb2-vir not needed). `src/` of e2-jb2 and e2-c4 is identical
(`git diff --stat refs/tmp/e2-jb2 refs/tmp/e2-c4 -- src` is empty), so every difference below is a test-source difference.

## 1. regen_vpr.py and vprdiff.py
- `python3 scripts/regen_vpr.py --out build/e2-c4-regen`: exit 0, "files expected 7808, written 7808, missing 0 (28 s at -j 32)".
- `python3 scripts/vprdiff.py build/e2-jb2-regen build/e2-c4-regen`: exit 1 (it reports differences): "compared 7808 entries
  (7784 in both): 7780 identical, 4 differences"; "24 entries only in new"; no entry only in old (checked by a `LC_ALL=C`
  comm of the two MANIFESTs: only-old empty).
- The 4 differing entries, all four in the `git diff --name-status refs/tmp/e2-jb2 refs/tmp/e2-c4 -- tests doc/modules/ROOT/examples` list (both are `M` there):
  tests/memory/negative/ptr_arith_add_null.c (c++20, c23: vpr and vpr.map); tests/memory/ptr_step_seq_call.c (c++20, c23: vpr and vpr.map). In the list: yes, all four.
- The 24 new entries = the 12 `A` files of that list x 2 modes, each in the list (the 12 Task 18 files, six pairs):
  negative/ptr_arith_copy_cond_wrong.c, negative/ptr_step_{global_alias_loop,main_alias_loop,main_null_loop,member_alias_loop}_wrong.c,
  negative/ptr_step_owner_alias_wrong.c; ptr_arith_copy_cond.c, ptr_step_{global_alias_loop,main_alias_loop,main_null_loop,member_alias_loop}.c,
  ptr_step_owner_alias.c. In the list: yes, all 24. (pointer_step.c is not new against e2-jb2: it was already in that baseline.)
- Nothing differs outside the list; no unexpected entry other than the list's own M files (vprdiff labels those 4 "UNEXPECTED" only because it has no allow-list given).
- `python3 scripts/lint_viper.py build/e2-c4-regen`: exit 0 (319 s), "lint_viper: 7808 files clean (run 20261203T001531Z-495c38d7)" (the MANIFEST tie held: 7808 = expected).

## 2. The session's VIR cases through the harness
- From lane build/vir-selftest (generated at f9774f1b by instance 4's Task 1; 3725 cases, 7450 files), every `e2a_*` and `e2b_*`
  file (the .vpr with its .vpr.map) copied into a fresh build/e2-c4-vir-e2: 162 files = 81 cases (54 e2a_ + 27 e2b_).
- `python3 scripts/run_tests.py --expect-passed 81 build/e2-c4-vir-e2`: exit 0 (20 s), "81 passed, 0 failed, 0 skipped".

## 3. rejections.py
- `python3 scripts/rejections.py build/e2-c4-rej.txt --base build/e2-jb2-rej.txt`: exit 0 (14 s), 2758 runs, 4221 lines (scalar
  1030/1070, memory 1391/2795, vlibc 76/79, annotations frontend-error 261/277), wrote build/e2-c4-rej.txt, "identical to
  build/e2-jb2-rej.txt"; no exit 3, no mismatch. (Task 18's files carry no `rejected` row, as expected.)
