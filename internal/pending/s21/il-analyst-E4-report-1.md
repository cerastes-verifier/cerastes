# il-analyst-E4, report 1 (S21 session 1): the four mb_beside_heap cases and the tests for joined rows + E4

## Outcome
Done; every check I was given is green. No finding: the text I derived from record 0087 item 5 ("Once") and the code before reading any emission
(S/il-analyst-E4/derived.txt) equals the emission in all six lines, and no case changed outcome.
Snapshot refs/tmp/s21-s1-b1 = 0659656b1c (parent 6ae35522f3), worktree S/b1-wt, frozen S/frozen/b1.

**One thing to take before committing:** after my snapshot, internal/decisions/0087-loop-owners.md and internal/notes/m8.md were staged in b1src
(not by me; m8.md written 13:12). They are not in the ref. src/, tests/, doc/ and encoding.md in b1src equal the ref.

## Changed expectation lines (src/viper/selftest_cases72.inc; question 2304)
`mb_beside_heap_lit` and `_vacuity`:
  old  required: `kl_h1__0 := perm(lvloc(block_of(v_p__1)).lv)` (to end of line); forbidden anywhere: `? (write`
  new  required, each to end of line:
       `kl_h1__0 := perm(lvloc(block_of(v_p__1)).lv) - ((lvloc(block_of(v_p__1)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)`
       `kv_h1__0 := perm(v_p__1.v_int)`
       `kd_h1__0 := perm(v_p__1.d_int)`
`mb_beside_heap_ro` and `_vacuity`:
  old  required: `kl_h0__0 := perm(lvloc(block_of(v_p__0)).lv)`; forbidden anywhere: `? (write`
  new  required, each to end of line:
       `kl_h0__0 := perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(GB_K__0())) ? (write / 2) : none)`
       `kv_h0__0 := perm(v_p__0.v_int) - ((((block_of(v_p__0) == GB_K__0()) && (0 <= offset_of(v_p__0))) && (offset_of(v_p__0) < 2)) ? (write / 2) : none)`
       `kd_h0__0 := perm(v_p__0.d_int) - (` the same test as kv ` ) ? (write / 2) : none)`
- The forbidding check is gone for these four only (their text now has `? (write`); the kv/kd pins are new. The cell and global cases keep their
  two assertions, string for string (the shared lambda `beside_check` got a branch for the heap kind).
- Also changed: the titles of the two heap cases ("its snapshots are the plain perm(..)" was no longer true) and the two comments above them.
- Already in the patch: selftest_cases124.inc, loopshare_two_literals_after_live_keep, row count 6 -> 9 (two lines). No other expectation.

## Checks (frozen b1)
| check | result |
|---|---|
| self-test (S/il-analyst-E4/st.log) | 6235 lowering, 2012 rejection, 0 problems |
| Silicon, one at a time, the four cases (sil4.tsv) | heap_lit verified; _vacuity 1 error `assertion.false` @ L171; heap_ro verified; _vacuity 1 error @ L168; as their `// expect` lines |
| harness, `-j 1`, 51 files x 2 modes (rt.log) | 186 passed, 0 failed, 0 skipped (102 verifier runs + native-ok, clang 40 and GCC 40) |
| run_tests.py --check-headers over b1src | 16627 of 16627 ok, 0 orphan goldens, 1 skipped; every added twin exists |
| format.sh --check in b1-wt | 191 files conform (my first edit did not; fixed before the ref) |

## Tests (S/b1-list.txt, 9 files added)
| file (tests/memory/...) | expected | c23 | c++20 |
|---|---|---|---|
| heldgroup_loop_const_array_pointer_read.c | verified, native-ok | PASS | PASS |
| heldgroup_loop_literal_beside_heap_write.c | verified, native-ok | PASS | PASS |
| heldgroup_loop_literal_pointer_read.c | verified, native-ok | PASS | PASS |
| negative/heldgroup_loop_const_array_pointer_write.c | permission @ L19 | PASS | PASS |
| negative/heldgroup_loop_literal_or_heap_write.c | permission @ L31 | PASS | PASS |
| negative/heldgroup_loop_literal_pointer_after_keep.c | permission @ L25 | PASS | PASS |
| negative/heldgroup_loop_literal_pointer_write.c | permission @ L17 | PASS | PASS |
| negative/heldgroup_loop_two_literals_equal_after_live_keep.c | permission @ L24 | PASS | PASS |
| negative/heldgroup_loop_two_literals_predicate_after_live_keep.c | permission @ L35 | PASS | PASS |
| negative/main_args_loop_literal_free_heap.c (existing) | permission @ L25 | PASS | PASS |
The other 41 existing `heldgroup_loop_*` files: PASS in both modes. The first seven new files are byte-identical to W's untracked copies.

## Not run
check.sh, rejection texts, corpus regeneration and refusals (yours), lint_viper.py and its suites, Silicon on the other self-test cases, mutation lanes,
clang4. No counsel call. Nothing of mine is running. Left in place: S/b1-wt (include/ compiled into frozen b1), S/il-analyst-E4/st (self-test output).
