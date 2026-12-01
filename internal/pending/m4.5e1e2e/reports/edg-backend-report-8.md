# edg-backend report 8: the lint (tm-d16) over the self-test output of il81 (slice 2's first part)

2026-12-01. Measurement only: no tree file changed, no lint rule touched. Run with build/m4.5e1e2e/lintmeas/lintmeas.sh il81 refs/tmp/e1e2e-il81 refs/tmp/e1e2e-tm-d16: composed ref refs/tmp/e1e2e-lm-il81 (11369124a7: j1's tree, src/vir and src/viper of il81 = d4781521, scripts of tm-d16 = e1a1f0e9), shipped to lane `edg`, built, the self-test written there, copied to build/m4.5e1e2e/lintmeas/il81/vir, linted in the glob form with the composed ref's own lint (`git archive` scratch tree, build/m4.5e1e2e/lintmeas/il81/lintroot). The verbatim problem lines: **build/m4.5e1e2e/lintmeas/il81-vir.txt** (975 lines, paths `vir/<case>.vpr:<line>:`).

## Self-test
`cerastes-vir-selftest`: **3,529 lowering cases, 581 rejection cases, 0 problems** (as expected). Lint: `lint_viper: 975 problems in 3529 files` (the 3,529 are the files linted), rc 1.

## 1. Older cases and cube cases are clean under tm-d16
**Every older case (3,351) and every `e1e2f_cube_*` case (62) draws no problem line** under the tm-d16 lint (0 lines outside the shapes below; the tm-d16 lint is not tighter on them than j1's). The 8 new `e1e2f_mp_*` cases are clean too. All 975 lines are in two families: the 85 `e1e2f_wmat_*` cases (676 lines, exactly as report 7: allocation 85, zero fill 69, `forall` 455, `old[label]` 67; the same four kinds, no change) and 23 of the 31 new cases (299 lines).

## 2. The new cases (31: 8 `e1e2f_mp_*`, 23 `e1e2f_mprange_*`)
- `e1e2f_mp_*` (row parameter whose row is a matrix, contract reads, cube passed, forwarded whole, address formed, unused, read or write without an atom): **all 8 clean**: address_formed_fail, contract_reads_ensures_old_decreases, contract_reads_keys, cube_passed, forwarded_whole, read_without_atom_fail, unused, write_without_atom_fail.
- `e1e2f_mprange_*` (ranges over matrices, `owns_range`/`reads_range` on a row parameter `int a[][2][3]`): **all 23 draw problems, 299 lines in two kinds** (both NEW, since neither is in the four known kinds).

### The new kinds, each quoted once verbatim
**Kind N1, "row ranges ... no length fact" (216 lines: 108 at a `requires`, 108 at an `ensures`; 23 cases):**
`vir/e1e2f_mprange_write_read.vpr:40: the row ranges `j` over `0 <= j && j < 2`, which no length fact of this `requires` states for the block `member(<place>, 0)` it indexes (decision 0064 item 17: each inner bound variable ranges over exactly the count its block's length fact states)`
(the `ensures` form of the same text, same file, line 52: "... of this `ensures` states ..."). Every N1 line is a three-binder row `forall k, j, l` over `0 <= j < 2` and `0 <= l < 3`, in the `requires` or `ensures` of the callee-or-self method with the matrix row parameter.

**Kind N2, a `forall` that is not the shape (83 lines; 23 cases), a variant of the known "`forall` outside the shapes" kind with a NEW tail, the length fact of a matrix row parameter:**
Verbatim (file `e1e2f_mprange_call_forward_owns.vpr`, line 100, an `assert`; the `requires` and `ensures` forms differ in their tail, e.g. `p_a__0`, and stand at lines 39 and 51 of `e1e2f_mprange_write_read.vpr`): `` `forall` outside the shapes of decision 0059: the `alloc_arr_<t>` and `zero_arr_<t>` contracts, a marked range row (`assert`), the range `exhale` and item 8's loop conjuncts (and `domain Block`'s axioms) and decision 0060 item 16's range-atom rows (the quantifiers of a method's `requires` and `ensures` and their pure `assert` rows): `len(member(loc(block_of(t__0),k),0))==2` is not `len(member(<chain>, <literal>)) == 1` with a chain rooted at the slot `loc(block_of(t__0),k)` ``. It stands at the row `forall k :: { loc(block_of(t__0), k) } (offset <= k < offset + n) ==> (len(member(loc(block_of(t__0), k), 0)) == 2 && forall k1 :: ... (0 <= k1 < 2) ==> len(member(loc(member(loc(block_of(t__0), k), 0), k1), 0)) == 3)`: the length fact of a matrix row parameter (the matrix's own count 2 and, nested, each row's count 3). By position: 27 at a `requires`, 27 at an `ensures`, 29 at an `assert` (the call-site shape row): 83 in all.

### The known kinds in the new cases
None: no allocation-method, zero-fill or `old[label]` line occurs in the 31 new cases (they have no shape (ii) local and no loop).

### By case (lines: N1 + N2)
| Cases | N1 | N2 | Total each |
|---|---|---|---|
| e1e2f_mprange_call_forward_owns, _call_forward_past_fail, _call_forward_reads, _call_reads_given_owns_needed_fail (4) | 16 | 6 | 22 |
| e1e2f_mprange_two_owns_calls_in_one_expression_fail, _two_reads_calls_in_one_expression (2) | 8 | 4 | 12 |
| the other 17: contract_read_old_and_decreases, contract_read_old_wrong_fail, contract_read_third_index_fail, cube_to_a_reads_callee, cube_to_a_reads_callee_wrong_value_fail, cube_to_an_owns_callee_loses_the_values_fail, cube_too_many_matrices_fail, cube_uninitialized_to_a_reads_callee_fail, unatomed_q_beside_the_range_unused, unatomed_q_write_fail, wf_tie_other_first_index_fail, wf_tie_other_second_index_fail, wf_tie_other_third_index_fail, wf_tie_owns_fail, wf_tie_reads, write_read, wrong_postcondition_fail | 8 | 3 | 11 |

(4 x 22 + 2 x 12 + 17 x 11 = 299.) Every `e1e2f_mprange_*` case has N1 in exactly the same count as its number of three-binder row groups (4 rows per contract: value `acc`, flag `acc`, flag value, range), and N2 once per length fact (per contract, and per call's `assert`).

## 3. Where the new kinds stand (by the row's kind on the line)
Counted over all 299 lines by the Viper text on the line:
| Kind | Row on the line | Lines |
|---|---|---|
| N1 | `acc(loc(...).v_int)` permission row (the value cell), full amount | 30 (requires 15, ensures 15) |
| N1 | `acc(loc(...).d_int)` permission row (the flag cell), full amount | 30 (15 + 15) |
| N1 | `acc(loc(...).v_int, amt_0)` and `acc(loc(...).d_int, amt_0)`: a row with an amount, the `Perm` formal of a `reads` parameter | **48** (24 value + 24 flag, requires and ensures, the 12 `reads` cases) |
| N1 | the flag value row `loc(...).d_int` (the definedness, no `acc`) | 54 (27 + 27) |
| N1 | the range row (`-2147483648 <= loc(...).v_int && ... <= 2147483647`) | 54 (27 + 27) |
| N2 | the length fact `len(member(slot, 0)) == 2 && forall k1 ... len(...) == 3` | 83 (requires 27, ensures 27, `assert` 29) |

Answers to the question:
- **Kept-flag site: no.** There is no loop, no invariant and no `old[label]` in any new case (grep: no `old[` and no `while`/`invariant` in any e1e2f_mp*.vpr); the "flag value row" (`.d_int`) of N1 is the callee's `requires`/`ensures` definedness row, not a loop's `kept_flag` row.
- **Guard site: no.** All 216 N1 lines have exactly the plain bounds antecedent `offset <= k < offset + n && 0 <= j < 2 && 0 <= l < 3` (checked by pattern on every line), with no extra conjunct and no guard on the row; the N2 rows are bounds-only too.
- **Amount site: yes for 48 of the 216 N1 lines** (the 12 `reads` cases' `acc(..., amt_0)` rows: `e1e2f_mprange_call_forward_reads.vpr:41, 42` is an example), but the same text is drawn by the 168 N1 lines without an amount (full-permission `acc` rows, the flag value row, the range row), so the refusal is not caused by the amount: it is on the same three-binder row shape whatever its row kind, which is what the lint's rule "each inner bound variable ranges over exactly the count its block's length fact states" checks and fails to find.
- By the text of the two kinds: N1 says "no length fact of this `requires`/`ensures` states" and N2 is the refusal of the one length fact the contract has (a two-level `len(member(slot,0)) == R && forall k1 ... len(...) == C`). Observed, not tested: every contract that draws N2 draws N1 for its rows, and no contract draws N1 without N2 (27 N2 lines at `requires` and 27 at `ensures`, against 27 `requires` and 27 `ensures` contracts with N1 rows). The likely reading is that the lint's length-fact recogniser (`len(member(<chain>, <literal>)) == 1` shape, per the N2 tail) accepts a one-level fact and so finds no fact for the matrix, after which every three-binder row is refused with N1. I did not change a rule to test it.
- So the lint work for slice 2 is two items on the same family of rows (accept the two-level length fact; then the three-binder rows, with or without an amount) and neither is a kept-flag, guard or amount rule in particular. Whether it is "ordinary work" is for the test-mutator and the coordinator: it is the item-17 rule extended by one level (the lint already accepts these rows for the cube local and the two-dimension row parameter: every older `e1e2e_rowrange_*`, `e1e2e_rowparam_*` and `e1e2f_cube_*` case is clean).

## 4. N2 by position and by tail
assert 29, requires 27, ensures 27 (83). By the slot the tail names: `p_a__0` 48, `p_b__0` 22, `t__0` 11, `t__4` 2 (83). 216 N1 + 83 N2 = 299 lines. The verbatim lines in il81-vir.txt are the evidence; a table by method can be made from that file.

## What did not run
No experiment changing a lint rule (so the N2-to-N1 link is read from the text and counts, not tested); no `check.sh`; no Silicon run; the c++20 form (the self-test output has one text for both modes); a re-run of j1's lint over il81 (only tm-d16's was run, as asked).

## Lane `edg` at the end
Re-shipped refs/tmp/e1e2e-edg3e (= edg3): HEAD 8676519865, `git status --short` empty, built rc 0, `kOpenDepth3 {false}`. Lanes `work`, `il`, `audit`, `base` untouched. Local throwaway: refs/tmp/e1e2e-lm-il81.
