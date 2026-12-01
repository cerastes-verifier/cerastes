# il-analyst report 8 (instance 5): audit A3's batch (findings 2, 4, 7 and the backstop of 397)

2026-12-01. Nothing committed. Lane `il` ends on il124, `git status --short` empty, built (the mutations were reverted with `git checkout` and rebuilt).

## SNAPSHOT TO JOIN: refs/tmp/e1e2e-il124 (src/vir + src/viper). VIR_CASES_MIN = 3631 (was 3618; +13 lowering cases). Rejection cases 586 (was 584; +2).
(A ref refs/tmp/e1e2e-il122 also exists and is a stale first try: it has the wrong atom amounts and 6 problems; il123 = il124 minus the two rc cases and two comments. Join il124.)
Keep copies: this tree's check/lower/cases38 are in the worktree (no keep copy made; il124 is the ref).

## Conditions as run (il124, lane il)
| | result |
|---|---|
| (a) Mac compile + format | Mac compile links; `scripts/format.sh --check`: **94 files conform** |
| (b) self-test | **3,631 lowering cases, 586 rejection cases, 0 problems** (`build/e1e2e-il-il124.out`) |
| (c) Silicon over the 13 new cases | `run_tests.py --expect-passed 13` over a directory holding exactly them: **13 passed, 0 failed (10 s)**. (First run of the cases, il122, had a bug of mine: the second atom of `g_mr`'s `requires` carried amount 0 where the checker wants 1; fixed, the il122 ref is that stale tree.) |
| (d) older outputs byte-identical | the sha256 list of il124's output minus the 13 new case files equals il110's list (7,236 files): empty diff. Total il124 files 7,262 (= 7,236 + 13 x 2), `differing or missing vs base: 0`. |
| (e) mutations | below |

## 1. Finding 2: a range over matrices against a range over rows (13 cases, `define_three_dim_matrices_against_rows_cases`, selftest_cases38.inc; call added in selftest.cpp)
Callees (trusted): `wm`/`rm` own/read the matrices of `int (*a)[2][3]`, `wr`/`rr` own/read the rows of `int (*b)[3]`; `f` has `int c[2][2][3] = {0}`; the matrices' argument is `el(&c, 0)` (the decay `c`), the rows' argument is `el(el(&c, i), 0)` (the decay of the matrix `c[i]`).
Sequencing (each `fail_only("unsequenced", <the second call>, 1, 0)` unless noted):
- `e1e2f_mrows_seq_own_own_fail` `wm(c, 2) + wr(c[1], 2)`; `e1e2f_mrows_seq_own_own_rows_first_fail` `wr(c[1], 2) + wm(c, 2)`; `e1e2f_mrows_seq_own_own_first_matrix_fail` `wm(c, 1) + wr(c[0], 1)`;
- `e1e2f_mrows_seq_own_read_fail` `wm(c, 2) + rr(c[1], 2)`; `e1e2f_mrows_seq_read_own_fail` `rm(c, 2) + wr(c[1], 1)`;
- verifying: `e1e2f_mrows_seq_disjoint_neighbour` `wm(c, 1) + wr(c[1], 2)`; `e1e2f_mrows_seq_read_read` `rm(c, 2) + rr(c[1], 2)`.
Pairing at a call (`g_mr(a, n, b, m)` owns both ranges; `fail_only("permission", <call>, 1, 0, "which may be one object")`):
- `e1e2f_mrows_call_all_matrices_and_rows_of_the_second_fail` `g_mr(c, 2, c[1], 2)`; `e1e2f_mrows_call_first_matrix_and_its_rows_fail` `g_mr(c, 1, c[0], 1)`; `e1e2f_mrows_call_both_matrices_and_one_row_fail` `g_mr(c, 2, c[1], 1)`; `e1e2f_mrows_call_symbolic_fail` `g_mr(c, n, c[i], 2)` with `0 <= i < n <= 2`;
- verifying: `e1e2f_mrows_call_disjoint` `g_mr(c, 1, c[1], 2)`; `e1e2f_mrows_call_disjoint_vacuity_fail` the same followed by `check(false)` (the check is reached: the call is not vacuous).
**Mutant m1 (the auditor's line, added in `leaf_ranges_disjoint` before `auto first = ...`) applied in lane il on il123's tree** (the 13 cases are identical in il123 and il124): the self-test stays 3,631 / 584 / 0 problems (as the auditor found: nothing in the self-test's own expectations fails because those expectations are checked by Silicon, not by the self-test), and Silicon over the 13 cases (`run_tests.py` on the mutant's output) gives **4 passed, 9 failed**: FAIL = the five sequencing cases (`seq_own_own_fail`, `seq_own_own_rows_first_fail`, `seq_own_own_first_matrix_fail`, `seq_own_read_fail`, `seq_read_own_fail`: "expected errors, but the program verified") and the four failing call cases (`call_all_matrices_and_rows_of_the_second_fail`, `call_first_matrix_and_its_rows_fail`, `call_both_matrices_and_one_row_fail`, `call_symbolic_fail`: the expected `assert` at the pairing row missing and an unexpected `precondition:insufficient.permission` at the call instead, the fail-closed exit the auditor saw). PASS under the mutant: the three verifying/neutral ones (`seq_disjoint_neighbour`, `seq_read_read`, `call_disjoint`, and `call_disjoint_vacuity_fail`: 4 passing). Lane restored (`git checkout src/vir/lower.cpp`, rebuilt).

## 2. The backstop of 397, completed
`AtomCollector::walk` (vir.cpp 1751-1815) pushes a guard for the right operand of `||` and for BOTH arms of a `?:` (`guards_.push_back(AtomGuard {e->a, true/false})`), so an arm of `?:` fills `AtomSite::guards` and the backstop sees it; no change to the backstop. New rejection cases: `e1e2f_rej_mprange_guarded_reads_range` (`n == 0 || reads_range(a, n)`) and `e1e2f_rej_mprange_guarded_in_an_arm_of_a_conditional` (`n == 0 ? true : owns_range(a, n)`). With the two cases of il121 that is four. Mutation (backstop disabled, `if (false && ...)`): **4 problems, all four guarded cases fail** (`e1e2f_rej_mprange_guarded`, `..._reads_range`, `..._in_an_arm_of_a_conditional`, `..._over_structures_with_a_matrix_member`). Reverted.

## 3. Finding 4 (the lost `[0]`): CAUSE FOUND, it is in the ENCODER (not my file). Not fixed.
`src/backend/encode.cpp` lines 2176-2190 (in the element-address builder, the block that follows `m->c_text = "&" + name + "[" + t + "]"`): for a base that is neither a named local (`av`) nor a named array, when the base's `c_text` is `&...` and contains `][`:
- `if (t == "0") { m->c_text = bt; }` keeps the BASE's text and drops the new literal-0 index: `a[i][0][0]` (base `&a[i][0]`, t = "0") becomes `a[i][0]`;
- `else if (bt ends with "[0]") { m->c_text = bt.substr(0, size-3) + "[" + t + "]"; }` replaces the base's last `[0]` by the new index: `a[0][0][l]` (base `&a[0][0]`, t = "l") becomes `a[0][l]`; `a[0][j][0]`: base `&a[0][j]` has no trailing `[0]` but t == "0", so it prints `a[0][j]`.
This matches every printout in the audit (`a[i][0][0]` -> `a[i][0]`, `a[0][0][l]` -> `a[0][l]`, `a[0][j][0]` -> `a[0][j]`, `&a[n][0]`, the loop invariant `a[n][0]`). The code is meant for depth 2: a base whose text ends in `[0]` there is the front end's folded DECAY of a row (`&g[1][0]` for `g[1]`), and an index 0 on it is that decay. At depth 3 through a pointer parameter the base `&a[i][0]` is a genuine row and the 0 is a real index, so the heuristic conflates the two. Why a depth-2 row parameter (`b[i][0]`) prints right (its base text `&b[i]` has no `][`, so the block is skipped: by reading) and a local cube prints right (a named array, `av != nullptr`, so the block is skipped) is by reading, not by a run. The fix belongs to edg-backend: apply the block only when the base is such a decay (for example when the root is a global/`static` named array: the encoder knows `base_expr`'s node kind, not just its text) and skip it when the root is a row/matrix-row parameter. My files print what the encoder's `c_text` says: lower.cpp `place = e.c_text.empty() ? place_text(ea) : e.c_text` uses the encoder's text first; `elem_place` itself computes the right text (`a[i][0][0]`) when asked, because the builder's `elem_place` walks the types. Not verified by a run on the gate-open encoder (my lane's encoder is the gate-closed one, which rejects `int a[][2][3]` at the declaration: so I could not reproduce the message myself); the diagnosis is by reading the encoder and matching the audit's six texts. Listed as a finding for edg-backend / the closing note.

## 4. Finding 7, comments only (check.cpp)
- near 573: the comment now says `row_param_type` gates nothing by itself today and that the range-atom rule (`range_atom_operands`) and the pure-function rule gate by `any_row_param_type`, which covers both.
- `holds_matrix_range`: a comment says it is UNUSED (nothing calls it since the loop refusal was lifted) and kept for the planning.

## Not run
`check.sh`, `run_tests.py` beyond the 13 cases, the lint over il124's output (the test-mutator's), a gate-open encoder run of finding 4, a Silicon run of finding 4's messages.
