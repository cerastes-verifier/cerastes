# lint-owner-7, report 1: the held lint (L3) rebased onto 1L

S = build/s21/s1, D = S/lint-owner-7.

## Outcome
The rebase is done: tree S/l1b, snapshot `refs/tmp/s21-s1-1bL` (2b7b690006, tree f48908ea10, parent `refs/tmp/s21-s1-1L`).
**Do not commit it yet: one fixture that EXPECTATIONS.md does not list fails under the new rule** (`S16BlankedLoopTests`, 1 of 3).

- Fixture: `scripts/testdata/s16/loop_blank_literal.vpr`. It was emitted before E4 and has the unsubtracted heap snapshot.
- The new lint gives 3 findings on it (`kl_h1__0`, `kv_h1__0`, `kd_h1__0`); the 1L lint gives 0.
- It is not from my rebase: 732a1bc30e's own `lint_viper.py` gives the same 3 findings.
- Proposed change (NOT applied): the three lines below, the map unchanged. In a scratch copy (D/cand) the class passes, 3 of 3.
  - `kl_h1__0 := perm(lvloc(block_of(v_s__1)).lv)` gains ` - ((lvloc(block_of(v_s__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)`
  - `kv_h1__0 := perm(v_s__1.v_schar)` gains ` - ((((block_of(v_s__1) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_s__1))) && (offset_of(v_s__1) < (offset_of(LIT_1()) + 2))) ? (write / 2) : none)`
  - `kd_h1__0 := perm(v_s__1.d_schar)` gains the same term as `kv_h1__0`
- It is not re-emitted: I did not find its C source.
- Of the 1037 files under `scripts/testdata`, this is the only one that the new lint refuses and the old one accepts.

## Set comparison
`git diff 1ae91979c3 732a1bc30e -- scripts` against `1L..1bL`, added and removed lines as multisets per file (D/sets.py): equal in all
7 files (lint_viper +127 -12, lint_mutate +35 -11, test_lint_viper +350 -3, test_lint_mutate +45 -2, loopshare_heap_const .vpr 242 and
.map 138), except one comment line: the whole re-emission of `snap_mb_beside_heap_ro.vpr` has b1's line 1 (+4 -4, not +3 -3).
Nothing of L2's rules is in the diff. No duplicate or undefined name; 1L has no other `_conjuncts`, so the clash of lint-owner-6 does
not arise here.

## Changed assertions and fixtures (all listed in EXPECTATIONS.md)
| Where | Old | New |
|---|---|---|
| `HeldSnapshotTests.NEW_FORM` | no `mb_beside_heap_ro` | `"mb_beside_heap_ro": 3` |
| `HeldClassTests.COUNTS` (178 to 212) | 17, 17, 51, 17, 17, 25, 17, 2, 15 | 20, 20, 60, 20, 20, 32, 20, 2, 18 |
| `snap_mb_beside_heap_ro.vpr` | three plain `perm(..)`; line 1 `// the same beside a read-only global `K`` | each less one term (equal to the three hand-changed lines); line 1 goes on `: liveness, value and flag snapshots each subtract `K`'s share` |
| `HeldGroupLoopRowTests` (`HELD_LOOP_VPR`, `mapped`, `places`, `test_no_row_is_due_after_an_owns_atom_that_does_not_come_back`) | no joined rows | the fixture has them; the helpers step over them |
| `testdata/loop_group_heap/loopshare_heap_const.vpr`, `.map` | none | new, byte for byte b1's emission (the map of the snapshot fixture is too) |

The other `snap_*` fixtures that come from self-test cases are byte for byte b1's emission; the two `real_*` ones have no case.

## Measured
| What | How | Result |
|---|---|---|
| b1 self-test, files written | `frozen/b1/cerastes-vir-selftest D/st-b1` | 6235 lowering cases written, 2012 rejection cases, 0 problems |
| lint of those 6235 | `runlint.py` (lint_vpr, 6 jobs, nice) and `lint_viper.py -j 6` (with the token stage) | both 0 findings |
| c2-regen, files with a group in a loop (745) | `select.py`, `runlint.py`, 6 jobs | 6 findings in 2 files, `negative/main_args_loop_literal_free_heap` (c23, c++20): the unsubtracted heap snapshot. c2's lowering is older than E4. The 1L lint: 0 on them |
| 36 test classes, one at a time, `CERASTES_JOBS=1` (26 of `test_lint_viper`, 10 of `test_lint_mutate`) | D/classes.sh (`classes.log`), each class checked to exist; no empty list | 416 tests; 34 classes OK, 2 red at first |
| `ReadOnlyBlockTests` (2 red) | again with `build/env.sh` and a link `S/l1b/build/tools/viper-tokens.jar` | 41 of 41 OK: the fresh tree lacked the tools |
| `S16BlankedLoopTests` (1 red) | see "Outcome" | open |
| `HeldSnapshotTests` after the fixture was replaced | with `build/env.sh` | 9 of 9 OK |

## Not run
The two whole lint suites, `check.sh`, `run_tests.py`, Silicon on any program. The c2 files were not re-emitted with b1. No counsel call.
Nothing of mine is running.

## Addendum: question 2309 and the E4 corpus
- The fixture change of question 2309 is applied in S/l1b: the three lines of `testdata/s16/loop_blank_literal.vpr` above, +3 -3, the map unchanged.
- Snapshot `refs/tmp/s21-s1-1bL` cut again: cc9ccbe87c (tree 61216760df, parent `refs/tmp/s21-s1-1L`), 8 files, all under `scripts/`. It replaces 2b7b690006.
- `S16BlankedLoopTests` 3/3, `HeldSnapshotTests` 9/9, `HeldClassTests` 3/3: all OK.
- Tool links in S/l1b/build (ignored, not in the snapshot): `env.sh`, `tools/viper-tokens.jar`. env.sh is W's: its paths name W, not S/l1b.
- E4 corpus S/b1/vpr: `lint_viper.py -j 6 S/b1/vpr` (with the token stage): 19965 files clean, rc 0 (D/b1-corpus.log).
- Not run: the whole suites. Nothing of mine is running.
