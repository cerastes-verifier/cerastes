# lint-owner-3 report 4 (S16 s1): part 1, the lint of Commit 1

**Outcome.** Part 1 is done, uncommitted in the s16 worktree's `scripts/`: Audit L's findings 1 to 3 and the added item (advisor report 3,
Commit 1 finding 2: the routing rule). The current lint was clean on the first build's text [R: 0 problems on
`cover_read_nobody_cell_wrong.c.c23.vpr`, both a1 and a2], so the rule is built. Patch: `L/part1.patch` (30 files: the four scripts and
`scripts/testdata/s16/`, lint-owner-2's lane A changes included). Test scripts: see §5.

`S` = `build/s16/s1`; `L` = `S/lint-owner-3`. [R] = output produced or code read this session; [I] = inferred.

## 1. Finding 1 (blocking): the guard compared exactly
`cover_guard_problems`: both guards must be `!(D)` with the `!` over the whole antecedent; disjuncts are compared as `canon_viper` forms
(redundant parentheses only), never `norm_viper`. `||` chains are flattened recursively (a three-term cover was read as two) and a leaf
disjunct `g && (res == a || res == b)` is two terms (before, it was never judged). Ablations show each half refuses one of c5 and c7.

## 2. Finding 2: a second or unreadable clause
Refused now: an `ensures` with a block token or the object's liveness that `_flatten_and` cannot read; in a covered bodiless method, a
cover that is not the emitted shape, two different covers, a token accessibility that is not a clause of its own (conditional, quantifier,
amount), a second block clause of a pointer read from `res`, such a pointer that is no emitted place (`0 + 0`, `loc(res, 1)`).

## 3. Finding 3: the share sum
`_lend_share_sum` reads the emitted form only: after ` - `, as the dividend (`((perm(..) - S) / (`), left-nested from `none`, each term
`((C) ? amt_N : none)`, `C` = `lvloc(block_of(<head's place>)) == lvloc(block_of(E))`, alone or after one guard, no second ` ? `, `amt_N`
declared in the method.

## 4. The routing rule (`lint_routed_reads`)
In a method's `ensures`, `(COND ? <leaf chain> : res.f)`: the chain picks distinct leaf cells; `COND` holds `res == L` for exactly those
leaves, each disjunct under no guard or its own structure's `!(p == null)` (never one on a `static`); and **`COND`'s disjuncts equal the
leaf disjuncts of the output object's cover in the same method**. A leaf link outside such a read is refused.
One change from the brief's wording: a parameter's structure that the contract owns with no null guard (`cerastes_owns(*s)` written by the
user) has none in `COND` either [R: the first draft refused 10 right a2 clauses, `owning_cover_mixed_nobody_leak`,
`owning_param_nobody_route_leak`], so the guard is pinned by the cover, not by the shape alone.
[R] Refused: the four first-build texts (c23, testdata) and 22 first-build files of a1's 80. Refused in a2's 12,910, base 12,830, c2 12,866,
B's assembled 12,860: 0.

## 5. Proofs [R]
- Test scripts on the final files (hashes `L/part1.sha256`): `test_lint_mutate.py` 104 OK (305 s); `test_lint_viper.py`: 2625 OK (1416 s).
- Rule-level sweep of the three changed rules (`L/a/sweep3.py`): a2, base, b1, c2 suite and self-test trees, lane C's c3 self-test and B's
  assembled tree, about 89,000 files: 0 problems.
- Full lint, `lint_viper` 6d2a016ce8fb (`L/a/fulllint.out`): lane A's 90 + 22, B's 295, c2's changed and new 36 + 12, a 1,126-file base
  sample: 0 refused. il-analyst-c3's 42 probe files: 8 refused, each with the same problem set as the base lint (not suite files).
- `lint_mutate`: new classes `s16-cover-ungrouped`, `-regrouped`, `s16-second-{same,respelled,conditional}`, `s16-share-form`,
  `s16-route-{cell,leaf,null-test}`; every S16 mutant on `testdata/s16` is refused at its line.
- `lint_mutate --new <final> --base <HEAD> --scope contracts --max-per-class 2` on 15 files (`L/lm/`, `L/lm.out`): regressions 0, clean
  mutants of the S16 classes 0.
- Audit L's mutants (`S/audit-l/mut`, `mut2`): c2 to c11 (not c7b), d1 to d5, every `s73`/`s140` mutant except `term_dropped` are refused.

## 6. Still clean, and why
| mutant | why |
|---|---|
| c7b, e3 | the lowering's own formula, other parentheses |
| `*_term_dropped`, `one_*` | a one-term sum: the base lint admits these; the lines are checked by Silicon |
| c12 | two edits: the carrier's null test respelled `!= null` AND the guard `false`: no carrier is seen. Not built |
| c13, c14, c16, c17 | the guard of the CELLS' cover, read by no rule (Audit L finding 5, older) |
| `row_*`; a routed read in a body's `assert` rows (leak row) | return rows: question 793, no rule |
| e4 | Audit L finding 6, older |

## 7. Deviations to report (not built)
- A value or flag cell's share sum in a return (`(perm(res.v_int) - ((none + (C ? write : none)) + ..)) / ..`: `reads(*r)` returning one of
  two `static` structures' ints) is refused as "the method holds no group", by the base lint's reading too: an older false refusal, no test
  has the program [R: `L/a/p/cells.c`, `L/a/gen/`; the base lint refuses it too, run: 6 problems base, 4 now, none new]. Its terms are
  `write`, not `amt_N`, so no version of this round's reading covered it.
- The routing rule reads `ensures` only, as asked.

No Silicon; two no-Silicon regenerations of the probe with frozen a2 (under `lane-c.slot`). Part 2 (the two hunks of `lv_c.py`) not started.
