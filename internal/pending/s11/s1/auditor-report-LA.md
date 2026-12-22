# Audit LA (S11 session 1): the lint's diff of Part A. Verdict: BLOCKING (1), 2026-12-22 01:29Z

Diff read: `git diff cd75cad7 0d4543c1 -- scripts` in `$S/audit-la-wt`. Oracle: `$S/base-wt/scripts/lint_viper.py`. Probes:
`$S/audit-la/`. Every lint run with `CERASTES_JOBS=1`; 4 Silicon runs, one at a time (beside the session's one `run_tests.py`
worker, `--jobs 1`). [R] = output I produced this session; [I] = inferred. Nothing in the repository was edited; no process of
mine is running.

## Outcome

- **Blocking 1: `lint_cell_place_chains` is silent on a lost value arm of ONE chain occurrence, and with it the suite's
  must-fail twin verifies** [R]. The rule compares conditions as sets of texts per method; the lowering writes a clause's chain
  twice (the `invariant` line and the prior of the next clause's line), so the second copy vouches for the first.
- The admission (I) weakens nothing I could find; the tightening only adds. The tests of both parts fail when the rule is off
  or weakened. No false alarm on five correct shapes the corpus does not hold.

## Blocking

**B1. `scripts/lint_viper.py:15595-15604` (the three closing loops of `lint_cell_place_chains`; `found[...]` at 15533 is one
dict per method, keyed by the condition's text).** Clause (iii) asks only that *some* value arm of the method has the framing
disjunct's condition, not that *each chain* that reads `q` has the arm.

Evidence, a real file of `$S/a1/vpr` [R]:
- Input `tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c.c++20.vpr` (the twin written for this rule;
  `expect: error invariant-entry @ L20`). Its cell value arm
  `((!tk_h1__0) && ((v_r__1 == v_r__1) && (kv_h1__0 > none))) ? v_r__1.v_int : ` stands on lines 97 (the invariant) and 98
  (the prior of the `decreases` row).
- Mutant `$S/audit-la/real/about_zero_drop1.vpr`: that arm removed on line 97 only (the chain there is the range arm and the
  dummy 0; framing lines 79 and 119 untouched).
- New lint: `1 files clean`. Base lint: `1 files clean`.
- Silicon, unmutated (`real/about_zero.slog`): `Silicon found 1 error`, the loop invariant. Mutant
  (`real/about_zero_drop1.slog`): **`Silicon finished verification successfully in 9.05s.`**
- The rule's own fixture, `scripts/testdata/s11/cell_chain.vpr` (`$S/audit-la/fixture/`): arm removed on line 97 only: clean;
  on line 98 only: clean; on both: refused (2 problems).

Second form, same cause (two pointers of one type, one loop) [R]: `$S/audit-la/two/two.c` (lint-owner's `twin2.c` plus
`int *t = cell()`), emitted by `frozen/a1` (c23, no Silicon). `two_swap.vpr`: on line 162 the arm of `r`'s own place takes the
condition of the neighbouring arm (`!tk_h2__0`, `v_r__1 == v_t__2`, `kv_h2__0`); line 163's prior keeps the original. New lint
clean; unmutated 1 error (loop invariant), mutant `Silicon finished verification successfully in 25.11s`. Clause (i) passes it:
each arm names exactly its own ghost and its own pointer. The same swap on the real
`negative/heap_array_loop_cell_array_and_member_wrong.c.c++20.vpr` (line 226; `real/aam_wrong_swap.vpr`) also lints clean
(not run with Silicon: that twin's error is a `check`, not about the chain).

Why it is blocking: table T-L's own criterion (a mutant that lints clean and lets a must-fail program verify needs a rule),
on a real a1 file, for the fault the rule exists to stop. The stated limit (report 3: "per method, not per loop ... another
loop holds the same text") understates it: one loop and one pointer are enough.

What would close it (not built, not tested): judge each chain occurrence. For every conditional chain that ends in the dummy
and reads `q.v_T` (what `_chain_reads` finds), its cell-place arms' conditions must be exactly the cell-place framing disjuncts
whose `q` it is; the same per flag chain. Tests: an arm removed per occurrence (the present `occurrence=96/97` cases remove
only the ghost from the condition, not the arm), and an arm swap on a two-tag fixture. Battery: the two classes (arm removed,
one occurrence; arm swap).

## Should fix

S1. **The battery has no class that removes or swaps an arm** (`$S/tools/lint_battery.py:195`: the read-chain edits are
`drop` and `flip` of the token ghost inside the condition). "value-drop: refused" in both reports means the ghost dropped,
not the arm. B1's two mutants are outside all 14936.

S2. **No must-fail case for B1 in `CellPlaceChainTests`** (`scripts/test_lint_viper.py:36588`): goes with the fix.

S3. **Wording of the 21-run prediction** (`lint-owner-b-report-1.md` section 4, "the twin's error stays"): `runs/06-flip-tk-
invariant.slog` has one error and it is not the twin's `check`: "Contract might not be well-formed ... v_r__2.d_int" at line
138. Not verified, so the classification (refused by Silicon) holds; the sentence does not.

## Notes

N1. The base lint is as silent as the new one on B1's mutants: the diff does not weaken there, the rule is incomplete.
N2. `range_atom_guards` (`lint_viper.py:15176`) calls `split_guard` without `strict`, so a `requires` text `c ? a : b ==>
forall ...` would give a G that Viper does not read as that clause's guard. The term must then hold that text in parentheses
and still only strengthens the place's guard [I]; no emitted text has it. Not run.
N3. Record 0067 item 1 lists "loop conjuncts of array and range places" under R, while the code calls
`loop_place_conjunct_problem` a G rule; `scripts/testdata/freeze/` is not in this tree. **Not determined** which the corrected
table says; it does not change the admission's verdict. What would settle it: the table's R list.

## The six questions

1. **Does the diff weaken anything? Not found** [R]. The only new acceptance is `guarded_disjointness_problem` returning
   `(True, None)`; every other path falls to the older rule unchanged or refuses. 13 mutants of the term in
   `heap_array_loop_range_maybe_null.c.c++20.vpr`, all 7 occurrences each (`$S/audit-la/adm/`):

   | mutant | new | base |
   |---|---|---|
   | unmutated; G in one more pair of parentheses | clean | 7 problems |
   | bare `!(E)` (the tightening) | 7 problems | clean |
   | no negation; `\|\|`; operands swapped; `==>`; G `true`; G `(p_m__1 >= 0)`; `!=` inside; G negated; G as `?:`; unparenthesized `true \|\| G && E` | 7 problems | 7 problems |

   Soundness of the admitted term [I, from the code]: it is used only through `loop_place_conjunct_problem`
   (`lint_viper.py:16116`), on `invariant` lines of a `while` and the rows held to exactly that guard; Silicon proves those
   invariants at entry and at the back edge before it assumes them, and `!(G && E)` lies between two guards the base already
   admits (no D term; the bare `!(E)`).
2. **What does the rule let through? B1.** Clause (iii)'s narrowing (a read with no chain) was not probed further.
3. **Positive identification: yes for what it judges** (exactly one literal `!tk_<tag>`, the equality's X the ghost's pointer,
   three named roles, anything else refused), with B1's hole in the comparison. **G: defensible** [I]: it re-derives no row,
   guard or amount; it holds the meaning of an assumed user invariant, which no checked row re-reads (0067 item 1, "facts in
   assumed positions"). See N3 for the admission's host rule.
4. **False alarms: none found** [R]. Correct programs emitted by `frozen/a1` (c23, no Silicon), new lint and base lint both
   clean: two loops (`fa/p1_two_loops`), nested loops (`fa/p2_nested`), `char` and `int` cells together (`fa/p3_char_int`), a
   stepped pointer beside a cell pointer (`fa/p5_stepped`), two pointers of one type (`two/two.vpr`). Lint only.
5. **Battery table** [R, from `lint-owner-b/run_list.log`, which finished after report 1]: 21 clean mutants, 0 verified, 24
   runs with errors (21 and the 3 unmutated twins). Classification right; see S1 and S3. I re-ran none of the 21.
6. **Tests fail when the rule is off or weakened: yes** [R] (`$S/audit-la/off/drive.py`, the two new classes, 20 tests,
   monkeypatched in memory): unpatched 0 failures; `lint_cell_place_chains` off 24; clause (iii) off 2; any G admitted 17;
   tightening off 1; admission off 23. The claim "24 failures" is reproduced.

## Reproduced, and not

- Reproduced: base 7 problems and new clean on `heap_array_loop_range_maybe_null.c.c++20.vpr`; 20 tests OK; 24 failures with
  the rule off; the unmutated about-zero twin's one error.
- Not run: the whole `test_lint_viper.py` (2571), `test_lint_mutate.py`, `format.sh`, any whole-corpus lint, the 608/718
  read-chain refusals, the identity of the 12620 a1 files, the c23 files of B1 (c++20 only for the real file), the other
  three files of the 28 refusals, Silicon on the false-alarm probes.
