# edg-backend (4th) report 1, M4.5e1f session 1: Merge M, phase 2 (2026-12-27, UTC)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1. Merged tree = 87a88f54dc
(full 87a88f54dcebc9d00fb3b353978ba1967999c153). No prover ran; nothing committed or staged; no source or test changed.

## Step A
- S/edg-backend-n/boot.sh: W's submodules edg c8a18a5c47 -> 9a224d16f2, vlibc 3e4d20f8fe -> 3d992b4 (the latter's objects
  fetched from GitHub, read only), then `bootstrap.sh --build-only`, 05:22 to 05:23, rc 0.
- S/g1-wt, S/frozen/g1 (mkwt.sh): clean -Werror build rc 0, 30 warnings, all third_party.
- Self-test 5691 lowering / 1792 rejection cases, 0 problems (check.sh's floor 5691 is right); lint 5691 clean (365 s).
- S/tools/static-stages.sh green (S/g1-logs/static.out): format 176 files, check-headers 14878/14878 (1 skipped), walker
  oracle 0 failed, docs build and doc-example checks 0 problems.

## Step B
Composition (S/edg-backend-n/composed.py): unleast.py's inverse first (only where a file holds the tagged statement), then
unorderd.py's; restored = text and map byte for byte main's (paths normalized).  Tried first on f1 against the old base:
V-A 20 and V-D 174 exactly.

| step | result | log / file |
|---|---|---|
| regeneration, -j 4 | 17894 written, 0 missing, 909 s, READY-vpr 05:41:36Z | S/g1/vpr, S/g1-logs/regen.log |
| composed inverse vs S/mbase/vpr | 17734 common: 17540 identical, 194 restored, 0 failed | S/g1-logs/composed.log |
| least / order D / both | 20 = V-A as a set; 174 = V-D as a set; 0 | S/g1/composed/v-*.txt |
| only new / only base | 160 (80 tests, all added by our commits) / 4 (the 2 removed pins) | S/edg-backend-n/cross.py |
| main's new tests | 520 programs (295 tests) in both trees: 0 differ; none has a least statement | cross.py, lists.py |
| self-test files | 5573 identical to f2 (ours before the merge), the other 118 to main's: all 5691 accounted for | (inline check) |
| rejections | records identical after paths (9534 lines); 6720 raw outputs, 0 differ | S/g1/rejections.txt |
| token corpus test | OK (196 s) | S/g1-logs/token.log |
| corpus lint (CERASTES_JOBS=1) | 17894 files clean, rc 0, 2904 s (06:38:15Z; filled in by the orchestrator from the log) | S/g1-logs/corpus-lint.log |

`composed.py` on the self-test files alone refuses 11: against main they differ only in comment lines (the case's
description and `// expect:` header, rewritten by our own commits); main's copies equal the old base's.

## T-K again (S/tools/keepers.py)
- Over S/mbase/vpr (main without our changes): 257 keeping contracts, 152 marked files (79 tests), expected V-A 30 files.
  V-A (20) lies inside it.  Expected and unchanged: 4 read-only-base files (const_array_lend_*), 4 removed pins, and
  main's new const_stat_struct_nested_keep_range.c (2 files): it lends `B.arr` of a `static const` struct, so record
  0081 item 3 keeps the first slot; its program is main's byte for byte, its expect (`error permission @ L23`) stands.
- Over S/g1/vpr: 547 keeping contracts, 290 marked files (148 tests); all 150 programs with a least statement are marked.
- main's new tests in the marked list: 10 (const_stat_{scalar,struct}_*keep*), none changed.

## Main's new tests and their expect lines
None of them is touched by our changes (no program differs), so there is no expect line to re-read for them.  Every
test in V-A or V-D existed at the branch's base; our commits already edited 8 of them (flips).

## Box
e1f-check: bootstrap ended `0` at 05:34:50Z; container idle (docker-init, `sleep infinity`); lane ~/cerastes-e1f/base clean
at 87a88f54dc; nothing else started.  S/tools/boxcheck.sh `run` now passes CERASTES_CHECK_KEEP_GOING=1 (it did not);
S/tools/boxwatch.sh new.  Ref refs/tmp/e1f-s1-check (mine) names the commit.  To start:
`S/tools/boxcheck.sh run refs/tmp/e1f-s1-check 24`, then `S/tools/boxwatch.sh`.

## Not run
The full check; any prover; the lint's three suites and harness self-tests on the merged tree (not on the list).

At 06:38Z nothing of mine runs: no process under this worktree, no monitor; e1f-check idle.  To clean at the session's end:
S/g1-wt (git worktree), ref refs/tmp/e1f-s1-check, the lane and container (`boxcheck.sh clean`).  W has uncommitted
edits under internal/ and plan.md (not mine); src, tests, scripts and doc are at 87a88f54dc.
