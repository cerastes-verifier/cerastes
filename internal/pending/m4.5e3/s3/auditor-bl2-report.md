# Re-read of the lint's repair after Audit BL (lint_viper.py 9a04bba8702d, S/l2-wt; Opus; 18:53 to 19:08 EST)

**Verdict: BLOCKING, two items, both B1.** B2, B3 and S1 are closed. No false admission found, no scalar row looser.
`A` = S/auditor-bl2 (programs `A/c`, planted text `A/v`, scripts `A/p`, a patched copy of the lint `A/patched`). Lines are of `S/l2-wt/scripts/lint_viper.py`.

## Blocking
1. **B1 is open for a member that no place holds** (19788-19789, `_loop_problems`). One row `==> false` of a member, whichever clause it belongs to, excuses every clause that reads it from having rows of its own.
   - `A/c/unh.c`: invariants over a global array the function does not hold, the first over `n == 0` elements, the second over 2. Unplanted: 4 Silicon errors. With all rows of the second clause gone (`X4`): lint clean, Silicon verifies.
   - Worse, the unplanted text is REFUSED (8 problems; l1 too, see 3): the lint refuses the right text and passes the wrong one.
   - `X2`: the same for a held member, by an extra `==> false` row over an empty range: lint clean, Silicon verifies (`empty.c`, 1 error before).
   - Not on item 11's list, no carrier in carriers-1.md.
   - Repair, tried in `A/patched`: delete the two lines. X1, X2, X4 refused; 0 hits on 132 emitted files (tests, examples) and 138 `fqm*`/fixture files, so `forall_struct_loop_member_false_alarm` does not need the exemption.
2. **B1, rows over another read's conditions.** Rows are compared with each other, never with the clause or `check` they serve. The second read's rows replaced by copies of the first's lint clean.
   - Silicon verifies the wrong program in all three I ran: two `check`s (`two_m1`), two invariants (`twoloop_m1`), an inner loop with the outer's range (`N3`). By lint only: `twoperm_m1`, `T3` (three clauses), `T8`/`T12` (three `check`s; in a run of T8 only the loop's error is left), `N2`.
   - Not on the list. No carrier: `forall_struct_check_second_read.c` covers two reads in ONE clause; over two clauses or `check`s only `fqm_loop_pairs(_wrong)` has different conditions, and Audit BL ran that one: it keeps its error.
   - Either (a) a sentence on the list and two must-fail tests, `auditor-bl/c/two.c` and `twoloop.c` (their planted runs are above), or (b) a rule, tried in `A/p/proto_p.py` (about 25 lines): each conjunct of a flag line or row but the type's range, the bound and the slot tests stands, negation taken off, in its clause or fact. It refuses all eight plants; 4 hits on the 132 files, all `forall_struct_loop_leaves(_wrong)` (reads at `k - 1`), so it needs an exception there. (a) is the smaller one.

## Should fix
3. **Legal text refused (fails closed, older than the repair: l1 refuses it too).** Two invariants over one unheld member (`unh.c`); a held member read after an unheld one that stands under the program's own guard (`dumr2.c`, `ord_x.c`). Cause: 19915-19919 reads an `assert`'s `?:` dummy without `under_path`.
   With `under_path=True` there, `unh.c` is clean, all plants stay refused, 0 hits on the same 132 and 138 files; it extends the listed limit "further conjuncts are not compared" to framing rows. `dumr2.c` and `ord_x.c` stay refused. Without it, no test can hold the text of item 1.

## Closed
- **B2: closed.** `dumr_p1`, `dumq_p1`, `dumq_p2` refused. New: a held member's dummy beside two unheld siblings; the sibling's row triggered on the held member; its rows in place of the held member's; the held member's own rows turned `==> false`: refused.
  Another root or binder: by reading only (the term holds both); the front end refuses the guarded programs that would show it.
- **B3: closed.** `twop_p1`, `twop_p2`, `uw_p` refused. New: 21 conjuncts (another interval, half a test, `!(..)`, a slot test with no place, the bound negated or shifted, a truth value), priors and consequents, on each framing, bound, flag, `wildcard` row of 5 texts: in loops only a repeated conjunct or the printed bound stays clean; in a `check` every narrowed flag and `d` row is refused (a flag row's consequent made true is clean only where an identical row of the second read stands beside it).
- **S1: closed** (`dumq.c`, `r4.c` clean; l1 refused both).
- **The loosened cover** (`clean`, 19382): sound by reading: a row that holds a dummy needs an earlier row whose conditions follow from its own.
- **False admissions:** Audit BL's battery again: 2,574 mutants, 0 looser than l1, 152 stricter; F1a fixtures 748, 0 looser than the base; scalar rows 1,241 cases, 0 looser, 0 stricter.

## Notes
4. `one_p1` still lints clean, as listed; its carrier is right by its text (I did not run it).
5. A `check`'s bound row may be narrowed or made true (44 + 16 clean plants). No wrong program follows by reading: the `wildcard` rows and the fact's own read ask for the permission. The list names only the VALUE field's row; add the bound row.

## Not covered
The full suites, `test_lint_viper.py`, `test_lint_mutate.py` and `lint_mutate.py` beyond reading its diff; the other emitted files; three binders; Part A2. The repairs were tried in a copy, not in the tree. 8 prover runs through memrun, one at a time; no process of mine is left.

# Confirmation over FINAL 3 (lint_viper.py 280bde25d872, S/l3-wt; 19:31 to 19:37 EST)

**CONFIRMED: both blocking items are closed; one wording point in the record, not blocking.**
- **The change is what I tried:** the two-line exemption gone, `under_path=True` for an `assert`'s `?:` dummy, nothing else in `lint_viper.py`.
- **Item 1:** X1, X2, X4 refused, `unh.c` admitted. New on `unh.c`: the second clause's framing rows alone (Y1), flag lines alone (Y2), flag and bound lines (Y3), one framing row a run (Y4) gone: refused.
- **Earlier plants:** the 10 of Audit BL and 11 of mine that l2 refused are still refused; `one_p1` clean, as listed. `dumr2.c` and `ord_x.c` stay refused (legal text, fails closed).
- **Item 2:** `forall_struct_reads_apart.c`, emitted by frozen b2 and planted by me with both copies at once: lint clean both times; unplanted 2 errors, at the second reads' flag row and flag line (vpr 68, 151); planted, Silicon verifies. A carrier. The limit's sentence and table row are in W's live record 0082, not in the l3 snapshot.
- **Nothing looser than l2:** 1,005 + 1,569 (Audit BL's battery), 748 (contract fixtures), 1,230 (`both_un2`, `three_l`, unheld members), 1,241 (scalar): 0 looser, 4 stricter (all right: an unheld clause without its flag line). 438 mutants of `unh.c` with l3 alone: the clean ones change a flag or bound line that says nothing for an unheld element, swap equal rows, or are a listed kind (`0 == 1`).
- **Legal files:** 271 (tests, examples, `fqm*`, fixtures): 0 refused.
- **Should fix, wording only:** the record (item 11 (5), "For the condition of a `?:` in an `invariant` line, also a `D'` that holds all the line's conjuncts", and the list's "an `invariant` line is covered by a row that holds further conjuncts") now also holds for a framing `assert`. By reading, only the clause restated in its prior gets that cover. The docstring of `_false_covered_by` ("inside the line's consequent") has the same gap.
- Not covered: `lint_mutate.py` beyond reading its diff (its two new exclusions skip lines that say nothing for an unheld element: right by reading), the full suites. 2 prover runs; no process of mine is left.
