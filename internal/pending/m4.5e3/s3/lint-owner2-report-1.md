# lint-owner2 report 1: Part F1b's lint, the last false refusal, Audit BL's repairs and the full runs (M4.5e3 session 3)

W = the worktree m4.5e3 (base f7956220ce); S = W/build/m4.5e3/s3. No commit. Finishes S/lint-owner-report-2.md (its rules stand as amended below).

## Files (W, all mine; hashes: S/lint-owner2-state.md, LINT F1B FINAL 3, unchanged since)
scripts/lint_viper.py, lint_mutate.py, test_lint_viper.py, test_lint_mutate.py, scripts/testdata/fq/ (README; new fixtures with maps, `git add -N`).

## Before the audit (briefing 1)
- `guarded` of forall_struct_loop_global_unheld.c: a cover's conjunct may FOLLOW from the line's (`_implied`: C value of a truth, `&&`, `!(A || B)`); a cover holds no literal `false` but as a
  `?:` else arm (before, a row that held the dummy itself covered a flag line); a framing `assert`'s `?:` by an earlier row of its run; leaf lines only.

## Audit BL (briefing 2)
- **B1.** A `check`'s group begins after the fact row of the `check` before it; its flag rows and `d` `wildcard` rows are the same (leaf, conditions). In a loop: entry and end rows pair exactly;
  every framing row not `==> false` has its flag line and (named array) its bound line over its conditions; every `invariant` line that reads a leaf has, since the clause before it (by the map's
  `invariant-entry`), its flag line and bound line. Mutator: a flag line, bound line or row is dropped wherever no identical line stays (per `check` group for flag rows).
- **B2.** The cover of a `?:` condition: for each leaf the first arm reads (where it reads none, each leaf the line reads nowhere), a `==> false` row whose FIRST set holds it and whose
  antecedent does not read it. My change to the auditor's trial: that row may itself hold an earlier dummy under the converse direction (`.v` under an unheld `.used`).
- **B3.** `_reach` is gone: every conjunct is compared. Bound line = framing row's antecedent; flag line = that, the row's test, the bound; `check` flag = `wildcard` rows. S1 closes.
- Also: N1 (body types on body lines only); a `check` row's antecedent with a slot test is refused; the end run of a loop goes on over a blank line or comment (before, a dropped row cut the run,
  so the mutants of the rows above it were refused for the wrong reason).
- Plants: refused all but `one_p1` (two reads in ONE clause, the second's rows all gone), `bf_p1`, `bf_p2` (binder-free reads, S2); every unplanted program clean.

## Audit BL re-read (S/auditor-report-5.md)
- The `==> false` exemption of the per-clause presence is gone; a framing `assert`'s `?:` dummy is covered `under_path` too (admits `unh.c`). Fixture `leaf_loop_unheld_clauses`, twin (X4),
  mutant (every flag and bound line of one clause dropped). X1, X2, X4 and the 12 round-4 plants are refused; `unh.c` is clean; `dumr2.c`, `ord_x.c` stay refused (legal, fail closed).
  Rows copied from another read's conditions: a limit, no rule. The mutator skips a drop of an unheld member's flag or bound line where another line of the same leaf and kind stays (it says
  nothing, or cannot fail alone).

## Runs on the final files (this workstation; no Silicon, no verifier run)
| run | result |
|---|---|
| test_lint_viper.py, whole | run by the orchestrator (S/orch/tlv), not by me |
| test_lint_mutate.py, whole, 2 shards | run by the orchestrator (S/orch/tlm), not by me |
| test_viper_tokens.py | 126 run, OK (1 skipped) |
| forall_* tests and doc examples (334 sources, S/frozen/b2) | 401 files, 0 refused |
| VIR self-test of S/frozen/b2 | 5918 files, 0 refused (only message: no MANIFEST) |
| the whole baseline S/base/vpr (holds corpus-sel) | 18336 files, 0 refused (-j 6) |
| T-S's planted faults | 14 of 14 refused, 14 siblings clean |

## Record 0082 item 11: the text the lint now is (for the orchestrator to put in)
**(3)** "the copy of a formal with a witness" -> "the local of the name and number of a formal with a witness (declared `Ref`)"; add: "a `requires` or `ensures` names no local, so the body's
types serve body lines only."

**(5), "A loop's rows over a leaf"**, replace the paragraph:
"A *place* of a loop is one of its own `invariant` permission rows over a leaf, a range or a cell (a cell under its amount, `(kv > none)`). A framing row stands in the entry run or in the run
that ends the body; its consequent is `false`, a binder-free read's place tests, or the `||` of the printed tests of the read's slot against places of THIS loop that hold the framed leaf at
the table's field in the read's structure type, each with that row's own base, interval, guard and amount; where the antecedent reads all of the trigger leaves but one, that one is in the first
set. The bound line and the flag line have their exact printed forms. **Asked over exactly the same:** a bound line over the antecedent and prior of a framing row of its leaf; a flag line over
that antecedent, that row's test and nothing else but the bound of its element; in both runs. **Presence, per row and per line:** each framing row of one run has one in the other with the same
prior, antecedent and consequent; each framing row that is not `==> false` has a flag line and, over a named array, a bound line over what it is; each `invariant` line that reads a leaf's value
has, since the clause before it, a flag line of that leaf and, over a named array, a bound line; and for each leaf whose value an `invariant` line reads
under a binder (outside `old`), both runs hold a framing row of it, the loop its flag line and, over a named array, a bound line whose first trigger set is that leaf's."

**(5), "A `check`'s rows"**, replace:
"A `check`'s rows are the run of `assert`s and permission snapshots that ends at the row mapped to the `check` and begins after the row mapped to the `check` before it. No row of it tests the
element's slot in its antecedent; its null, liveness, bound, `wildcard` and flag rows read no heap in their antecedent; for each leaf whose value a row reads there is an earlier flag row of
that leaf; its flag rows and the `wildcard` rows of the `d` field are the same pairs of leaf and antecedent, compared exactly. These rules speak of leaf classes only; no scalar row changes its
verdict."

**(5), the literal `false`:** after "admitted only in a loop's `invariant` line" add "(and, over a leaf, as below)". Replace "An unheld `bool` leaf .. (session 3)." by:
"**An unheld `bool` leaf** lowers to that literal; in a loop's rows over a leaf it is admitted. As a conjunct or a consequent: beside a row `P ==> forall D' ==> false` with the line's binders,
`P` of the line's prior or the loop's clauses, every conjunct of `D'` following from the line's (through C's value of a truth, `&&`, and `!(A || B)`), `D'` holding no literal `false` but as the
else arm of a `?:`. As the condition of a `?:`: for each leaf that the first arm reads (where it reads none, each leaf that the line reads nowhere) beside such a row whose FIRST trigger set
holds that leaf and whose antecedent does not read it, with `D'` following as above or `D'` holding all of the line's conjuncts and others besides (the read's path,
not compared; such a row may itself hold the dummy of an earlier read, covered on its own line). An `invariant` line needs the row in both runs (the entry run: directly before the loop), a
framing row earlier in the same run."

**"What the lint cannot check"**: in *Of a row*, replace "(but the rows of a loop and a `check` over a leaf: (5), presence)" by "(but, over a leaf, a loop's framing rows, flag lines and bound
lines and a `check`'s flag rows and `d` `wildcard` rows: (5))". Replace the leaf paragraph after it by:
"Over a leaf the lint also does not see: the wrong sibling leaf used alike in trigger, value, flag and framing; two reads of one leaf in ONE clause or `check` under different conditions, all
rows of one of them gone (carrier: a must-fail of S/auditor-bl/c/one.c, to be written); the rows of a read that names no binder (`p->m`, `p[r].m`), their being there or the sibling leaf's cell
in them (carrier for the framing rows: tests/memory/negative/forall_struct_loop_binder_free.c; none shown for its flag line); a `check`'s null, liveness, bound and value-field `wildcard` rows
being there (no verdict turns), and its bound row may be narrowed or made true (no verdict depends on it: the `wildcard` rows and the fact's own read ask for the permission); the extra
conjuncts of a `?:` cover that holds more than its line; rows asked over the conditions of ANOTHER read (rows are compared with each other, never with the clause or `check` they serve: the
second read's rows as copies of the first's lint clean; carriers: the two must-fail tests mutator-main lands, of S/auditor-bl/c/two.c and twoloop.c)."
**A refusal of legal text** (fails closed), for the list of those: a held member read after an unheld one that stands under the program's own guard (S/auditor-bl2/c/dumr2.c, ord_x.c).
Carriers owed to test-mutator: `one.c`, `two.c` and `twoloop.c` (mutator-main), and one for a binder-free flag line (or say why the row is redundant).

## Open
- Part A2's rule (d) (item 3 of briefing 1): NOT started. `old(..)` of a member is still refused; check.sh's lint stage is red on an A2 build's `fqm_old_*` files until then. Note for it: rule (d)
  must use the exact comparison (`_asked`) and the per-row presence, not the earlier text of rules.md.
- Not done of the audit's notes: N3 (a clause that reads the literal `0` for a leaf it triggers on, all rows gone: listed under "is not its dummy"), N4.
- No counsel call. No permission denied.

## Record 0082 item 11 as it stands in W: one sentence is incomplete (checked against FINAL 3)
"**A loop's rows over a leaf**": after "Each framing row (`false`, or tests of the slot) has one in the other run with the same prior, antecedent and consequent." the converse presence is missing.
Add: "A framing row that is not `==> false` also has a flag line and, over a named array, a bound line asked over what it is." (The paragraph states how a flag or bound line must match a row,
not that a row asks for them.) Nothing else found; "## Record 0082 item 11: the text the lint now is" above is superseded by the record's own text.
