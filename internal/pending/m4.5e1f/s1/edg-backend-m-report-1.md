# edg-backend (3rd) report 1, M4.5e1f session 1: Merge M, phase 1 (2026-12-27, UTC)

S = build/m4.5e1f/s1. main = 1d95a36f9e, ours = 625f0fa821 (Commit 1) plus W's working tree (Commit 2),
merge base c29229d6fd. Nothing was committed, staged, stashed or checked out in W.

## 1. Baseline tree
- S/m-base-wt: detached worktree of 1d95a36f9e, submodules of its own (cloned from the main checkout's, file
  transport, no network): edg 9a224d16f2, vlibc 3d992b4, silicon 6b540aa4, silver f02e7010.
- Built with `bootstrap.sh --build-only` under the common build lock (CERASTES_BUILD_JOBS=4); build/tools,
  doc/node_modules, silicon.jar and the stamps copied from W (those pins did not move on main).
- Frozen S/frozen/mbase (README 04:03:39Z). Self-test 5615 lowering, 1792 rejection cases, 0 problems
  (main's floors).
- Scripts: S/tools/mbase-setup.sh, mbase-baseline.sh (shellcheck clean), rehearse.sh.

## 2. Baseline files (S/mbase/)
| file | what | time |
|---|---|---|
| S/mbase/st | 5615 self-test cases (.vpr) | 24 s |
| S/mbase/vpr | 17738 programs and 17738 maps, expected 17738, missing 0 (regen_vpr.py -j 4); READY-vpr | 1125 s, 04:22:48 |
| S/mbase/rejections.txt | 6720 runs, 9534 lines | 247 s |
| S/mbase/rej-out | 6720 raw texts | 209 s, 04:30:24 |
| S/mbase/READY, steps.txt | every step rc 0 | |

No corpus lint (main's full check ran it). Logs S/mbase-logs. Disk: m-base-wt 6.3 G, mbase 1.2 G; the worktree
must stay while S/frozen/mbase is used (its include/ is compiled in).

## 3. Rehearsal (S/edg-backend-m/rehearse/: file by file with git merge-file over W's working tree;
also `git merge-tree` of refs/tmp/e1f-s1-d2, whose src, tests and include equal W's)
Conflicts, all at append points:
| file | what | resolution |
|---|---|---|
| src/viper/selftest.cpp | include list: ours 108 beside main's 106; main(): define_least_cases() beside define_cstl_cases(), define_rosg1_cases() | keep both |
| scripts/check.sh | floors: ours 5555/1717, main 5615/1792 | measure; expected 5673 / 1792 (plus Commit 3's cases) |
| internal/handoff.md (1 block) | ours M4.5e1f and the pin move's plan paragraph; main's "two sessions the pin move leaves" | main's text, our passage put back (plan 0) |
| internal/questions.md (1), status.md (1), notes/m8.md (1) | both appended at one place | keep both (status: ours is older than S15's: newest first) |

Auto-merged with no conflict: lower.cpp, lint_viper.py, lint_mutate.py, both lint tests, memory.adoc,
encoding.md, plan.md. emit.cpp and lowered.h: main did not touch them. No test file added on both sides;
record 0081 and selftest_cases107/108 are not taken by main; no question number 19xx in main's questions.md.

## 4. The auto-merged places, read
1. lower.cpp `call_atoms`: main's "3c" block emits `split` rows only, before "4."; our least statements go into
   `lead` in "4." after it. Main widens `own_param` to member paths beside a `const` scalar's or structure's
   block, and the amount row of "4." that we edit asks `own_param(x)` for the liveness term: such a lend takes
   the own amount there, with our least value and flag terms beside it (those stay plain `perm`, as the first
   slot's were). Proof: the corpus lint and unleast over the merged tree.
2. `may_be_read_only` against `Global::read_only`, now also true for `const` scalars and structures: `&K`,
   `&K.x`, `K.arr` (GlobalAddr behind MemberAddr/ElemAddr/Convert) give the first slot, and
   `held_globals(*fn_.f)` now counts those blocks for the pointer-local case. Both widen toward the first slot
   (fail closed); the statement's soundness does not rest on it (record 0081, T-A). Phase 2 may show programs
   with a `const` scalar or structure whose range lend changes back to the first slot (new on main: no
   expectation of ours names one).
3. Syntax check of the merged src (main's tree with our files; selftest.cpp with both lists kept):
   lower.cpp, emit.cpp, selftest.cpp compile with -Wall -Wextra -Werror (S/edg-backend-m/syntax.log).
4. lint_viper.py `_lint_vpr_once`: order is lint_least, held snapshots, kept static lends, held lends, kept
   walks, freezes, entry args, literals, read only. `unviewed` is taken after the least view, so main's new
   readers (lint_freezes, lint_entry_args, lint_read_only, lint_fn_cells) never see a least statement; the
   `inhale` rule reads `unkept`, also after it. No hunk of main's touches lint_vpr or _lint_vpr_variants.
5. lint_mutate.py CLASSES: 503, unique; our 21 (`least-*`, `orderd-*`) at indices 26 to 46, inside no family
   slice (only LEAST_CLASSES and ORDERD_CLASSES, by prefix); LEND_CLASSES is still the tail. All 14 family
   counts pinned in test_lint_mutate.py hold on the merged module (S/edg-backend-m/pins.py). No name defined
   twice in the four merged lint files but WHILE_WORD_RE, which every side already had.
6. The merged lint over main's own self-test output (S/mbase/st, 5615 files, pins at main's; log
   S/edg-backend-m/mbase-st-mergedlint.log): 88 problems in 20 files, every one "an owned marked row ... does not
   stand in the run right above its shape row (record 0081 item 4)", which is main's encoder without order D. The
   same 20 cases from Commit 2's self-test (S/e2/st) lint clean with the merged lint. So main's new shapes (3c
   splits, const object blocks, its lend rows) pass it. Both sides' changed fixtures (orderd, part_c, main's
   part_g1 and part_g2: 34 files) lint clean.

## Not run
No prover run. The lint's three suites, corpus lint, harness self-tests, docs and static stages over the merged
tree (phase 2). No trial merge with m5b or s15 (both are in main).
