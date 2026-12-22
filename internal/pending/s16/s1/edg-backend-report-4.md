# edg-backend report 4 (S16 session 1; agent edg-backend-3): lane B's no-Silicon proofs, independent run

Outcome: all five steps pass; no stop of plan section 7. The changed set is V-B's: 106 programs of 125 and 51 self-test
cases of 57, none outside; same lists as il-analyst-b's. No Silicon run (not mine here).
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1. Binary S/frozen/b1 (SHA256SUMS OK), tree
S/lane-b (equal to snapshot 1947c2a8fe0d when started), base S/base. [R] = output/code of this session, [I] = inferred.

## 1. Regeneration [R]
- lane-b's own scripts and tests, b1, -j 2: 12860 expected, 12860 written, 0 missing (965 s); S/edg-backend-3/vpr-b.
- vprdiff.py against S/base/vpr: 12626 identical, 202 differ (`vpr` only, no `.map`), 32 new (lane B's tests), 2 only
  in the base (the retired pin `heap_loop_null_root_receiver_false_alarm.c`, both modes).
- recvtest_pairs.py: 105 programs, 2364 changed lines (invariant 1372, assert 756, if 236), 3682 conjuncts, 0 outside
  vb-list; its only 2 "FAIL" lines are the retired pin (only in the base).
- The retired pin's base text with b1 (from S/base-wt, S/edg-backend-3/vpr-f1): 2 files, rule met, 8 lines and 16
  conjuncts each, maps equal. Total 106 programs, 204 files, 2380 lines, 3714 conjuncts = il-analyst-b's numbers.
- Final lists: S/lists/vb-final.txt (106: 102 tests, 3 long, 1 doc; base names, so the pin is listed under its old name,
  which lane B's tree has as tests/memory/heap_loop_null_root_receiver.c) and S/lists/vb-final-selftest.txt (51).
  Residual form: all 9 programs and both cases changed.

## Why 19 programs and 6 cases did not change (by rule, S/edg-backend-3/classify.py, classify.txt) [R]
Every listed conjunct (A != B) with root O of B, read in the BASE method: O is a local cell iff `O := alloc..()`; every
alloc_ method of the base outputs ensures r != null (6888 of 6888).
- local-cell O: 90 conjuncts, all bare in the new text (member-member 60, member-plain 20, plain-plain 10). This is the
  loop-places pass against cell places (`pl.recv != c.recv`, lower.cpp ~26766), which 19d leaves: never null.
- any other O: 576 conjuncts tested, 1 bare: `(v_q__3 != v_t__4)` of tests/memory/written_struct_two.c (c++20), the
  user's invariant `q != t` (its line 21), not a place guard.
- The 25 unchanged listed entries (19 programs, 6 cases) hold only local-cell O (24), or local-cell O and that user
  comparison (written_struct_two). receiver_count.py's "B's root is compared with null" filter over-counts local cells.
- Converse (no filter at all): the bare two-root receiver conjuncts left in loop guards of the new text have O a local
  cell (900) or a global's address (160), plus 2 occurrences of the user's `q != t`. No nullable root is left untested.

## 2. Rejections [R]
rejections.py --base S/base/rejections.txt -j 2: 4731 runs, 6873 lines, identical. rejtexts.py: 4731 runs, all exit 2;
0 differ from S/base/rej-out after replacing the two worktree paths (308 differ before).

## 3. Self-test [R]
b1's cerastes-vir-selftest: 4848 lowering cases, 1418 rejection cases, 0 problems. Against S/base/st: 51 changed (all
listed), 6 listed unchanged, 10 new `s16b_*`, none only in the base, no map changed; 415 lines, 459 conjuncts.

## Lint (plan section 3; beyond the five steps) [R]
lane-b's lint_viper.py (W's lint text, unchanged), CERASTES_JOBS=1: 61 self-test files and 234 suite files (changed and
new, the 32 new tests' included) clean.

## 4. Headers, format, docs [R]
run_tests.py --check-headers: 11019 of 11019 ok, 0 orphan goldens. format.sh --check: 142 files conform.
build_docs.sh: exit 0 (lane-b has no doc/node_modules: I linked W's for the run and removed the link; output in
lane-b/build/doc). check_doc_examples.py --html build/doc: 31 files, 578 blocks, 0 problems. The removed memory.adoc
sentence is gone from the HTML.

## 5. The diff against record 0065 19d [R]
- lower.cpp: `apart_receivers` and its two calls (add_place, the heap place); nothing else. It tests O for a heap place,
  or a non-cell non-global key; bare for two places of one root. The premise (every value place of O is off where O is
  null) reads right: add_place's guard starts `rootref != null`, the heap place's `gnull`, every later `.gv =` is an
  `and_` of the old guard.
- The rest: selftest_cases78.inc + 2 lines of selftest.cpp; memory.adoc (the lifted limit's sentence); encoding.md;
  15 new tests, the pin removed, and one comment line of heap_loop_null_root_receiver_declared_after.c (its `Pins:`,
  no `expect:`). No line outside the rule, its cases, tests or page.
- For the orchestrator at the landing [R]: internal/notes/m8.md:787 and record 0065 item 19b (line ~1132) still name the
  retired pin's path; 19d's V-B text says 125 and 57 ("As built": 106 and 51 changed, the rest local-cell over-counts).

## The box (18:37Z) [R]
m4.6-s11-check still up (2 hours), load 58 64 116, 226 GB available, many drone and cir containers. Nothing of ours
started; only `docker ps`, `uptime`, `free`.

## Not run
Silicon (changed programs, changed and new cases, new tests); check.sh; lint_mutate / T-L (lint-owner's).
No process of mine is running. Files written: S/edg-backend-3/, S/lists/vb-final*.txt, this report, my state file.
