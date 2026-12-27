# Audit L: the hardened lint (`S/l1-wt`, `lint_viper.py` = W's now, `cmp` equal), base lint as the oracle

**Verdict: BLOCKING, three items. All are holes of the second net; none is a wrong verdict of the tool today, and none is new (the base lint admits each).**
No text is admitted now that the base refused, and no corpus file is refused. B1 and B2 close with small rules that cost no corpus line; B3 closes with four phrases in the list.
`A` = `S/auditor-l`. Record read as it stands in W now (its list already holds `old`, the crossed binders and the two constants).

## Blocking
**B1. UNSOUND (net): the entry row that covers a literal `false` may stand in another state than the loop's entry.** `_false_guard_covered` takes any row of `runs.entry`, and `loop_framing_runs`
walks back over every `:=`, `var` and `label` line, so into the program's own statements. Item 11 (5) is sound only "in that state".
- Program `A/c/t5.c`: `int i = 0; i = 5;` then a loop whose invariant reads `b[0..i)` unowned, and whose body sets `i = 0`. Emitted text: Silicon reports 1 error, the entry row.
  With that row moved up one line, before `v_i__1 := 5` (`A/c/t5_moved.vpr`, map renumbered): both lints 0 problems, **Silicon verifies**. (The row at the body's end holds: `i` is 0 there.)
- On the fixture `forall_invariant_unframed_read.vpr` the hardened lint also admits between row and `while`: an assignment to `v_i`, to `v_n`, to the root `v_b`; a label that a `goto` reaches past the row
  (`A/hand2.py`). The run at the body's end is tight: a row before the increment, or an assignment after the row, is refused.
- The lowering writes no such line: over 581 loops with a quantified invariant, only `label lh_<n>` stands behind the first quantified entry row (`A/runs2.py`).
- Closes with: for the cover, only entry rows behind the last line that is no `assert`, no blank and no `label lh_<n>`; a twin with the moved row, one with a jumped-over row. Simulated (`A/fixcheck.py`):
  the 3 covered lines of the corpora stay admitted, `t5_moved` is refused. `loop_clause_scopes` keeps the wide run.

**B2. UNSOUND (net): rule (5) misses a literal `false` in two more places, and neither is "another spelling".**
- **The whole consequent of an assumed clause:** `requires forall .. ==> false`, and the same on `ensures`: admitted 31 of 31 and 17 of 17. The clause is `false` (the index 0 is always in the type range).
  `A/c/t6.c` (wrong `ensures r < 0`): Silicon 1 error; `==> false` planted on L43 (`A/plant/t6_false.vpr`): lint 0, **verifies**.
- **A read's own membership**, `(hit && false) ? read : 0`: admitted on 29 of 29 `requires`, 17 of 17 `ensures`, 18 of 21 `assert` of methods (lines with a `pf_` application are refused). The clause then speaks of the dummy.
  `forall_unindexed_read_wrong.c` planted on L55 and L81 (`A/plant/hit_false.vpr`): 1 error -> **verified**, lint 0.
- Closes with: the literal `false` consequent admitted only on an `assert` or a covered `invariant` line; no literal `false` conjunct in the condition of a `?:` under a user quantifier. Counted over the
  20,741 quantifier lines of both corpora (`A/count.py`): no `(false ?`, no `&& false) ?`, no `requires` or `ensures` with `==> false` (17 `assert`, 3 `invariant`). Else: two lines of the list with carriers.

**B3. The "cannot check" list still omits four faults the lint admits** (blocking by item 11's own sentence; each has a carrier, so words close it):
| fault | evidence | carrier |
|---|---|---|
| a `bool` element's flag read for its value (`.d_bool` for `.v_bool`; other types do not type-check) | `forall_bool_elements_wrong.c` L48, L74 planted: lint 0 | the same test: 1 error -> verified (run) |
| a read whose membership is false in another spelling, of another block or slot, or that is replaced by its dummy | admitted on every method `ensures` and `requires` tried that applies no `pf_` function (`A/mut2.txt`) | `forall_unindexed_read_wrong.c` (run with B2's plant) |
| a framing, flag or obligation row that is not there | `permission` rows dropped: 70 of 72 in methods, 67 of 87 in `__wf` lint clean (`A/drop.py`) | `viper_mutate.py`'s `assert-dropped` (by reading, not run) |
| a further conjunct in a row's antecedent that is not false but narrows it | 45 of 46 `assert`, 25 of 26 `invariant`, all 59 `__wf` rows | those of the false guard (by reading) |
Record 0075 item 14 already lists the last one and the places of a framing row; naming that list and 0061's beside this one would be the shortest repair.

## Notes
- N1 (net; the printer parenthesizes every operand, so no fault I can name writes it): the receiver rule tests only the prefix `offset_of(X)+`, so `loc(block_of(X), offset_of(X) + r == 0 ? 1 : 2)` is admitted; Viper reads the slot as 1 or 2.
- N2: `_framing_slot` and `over` compare name tails, not parsed names. By reading no two formals of a method can clash (the number at the end is the parameter's own).
- N3: on a line that applies a `pf_` function, the text outside the quantifier is not read (`.. || true` on such a line is admitted, as at the base). Not item 11's; no user quantifier's own text escapes.
- N4: `fq-false-guard` makes no mutant of an `invariant` line in a file with an unframed row, so no mutation class tests the cover; B1's twins should be one.
- N5: the join with M4.5e1f: its blanked `inhale` lines are walked over. By reading harmless for the cover (an `inhale` changes no variable and the row is asserted before it). Not run.

## Your questions
1. **Admitted now, refused at the base: none**, over 5,044 mutants of mine from 70 corpus files outside the battery (`A/mut.py`, `A/cmp.py`).
2. **H1 to H3, H6 hold.** Refused everywhere: a read at `q0 + 0`, through `offset_of(X) + q0`, over another root inside `old`, at a block of the trigger's element, through an `ite` receiver; a labelled `old`;
   a getter's application. Not closed, and by design: a class read replaced by `X` or `a[0]` (a binder-free receiver); I read "a binder-free read's root" in the list as covering it, but say so there.
3. The cover: another prior, trigger, conjunct list, one run only: refused (its tests, rerun); an `inhale`d row covers nothing and ends the run (by reading). The state: B1. `false` under a negation or an `ite`: admitted, on the list ("another spelling").
4. No receiver names a binder. `_receiver` returns None or refuses on `ite` groups, chains, sequence indices and labelled `old`; I found no text it misreads into an admission.
5. **No correct file refused.** 1,412 files with a user quantifier or a ghost in `S/k2/vpr` and `S/k2/st`: 0 problems; the 1,402 of `S/base` are the same texts. A root re-read under another type cannot
   be written: `(const signed char *)a` and `(unsigned *)a` are rejected by the front end (`A/c/t1.c`, `t2.c`). A loop with two quantified clauses, the first unframed (`t3.c`), and the new
   `forall_old_kept_wrong.c` lint clean.
6. The list: B3.

## What I did and did not do
- **Reproduced:** the 0 refused of the quantifier files; the four new test classes (19 + 3 + 1 + 4 tests, OK); no regression against the base.
- **Taken from the lint-owner's report, not rerun:** the other files of the corpora, the `g1` corpora and the merged lint, the 3,235 and 199 test totals, the battery.
- 8 Silicon runs through `memrun`, one at a time (t5, t5_moved, t6, t6_false, bool_flag, hit_false, the two unplanted originals), and one more whose plant showed nothing (`req_false`). None is left running.
- Not determined: whether each planted fault of B3's third and fourth rows turns a test red (`viper_mutate.py` not run); the hand mutants on C++20 beyond the corpus texts.
- Nothing written outside `S/auditor-l/` and this report; no commit.
