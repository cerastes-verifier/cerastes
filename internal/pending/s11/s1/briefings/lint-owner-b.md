# lint-owner-b (S11 session 1): one admission, then table T-L on Part A's real text

Read first `$S/briefings/common.md`; `$S/lint-owner-state.md`, `$S/lint-owner-report-1.md` to `-3.md` (you take over from
that instance); the plan's §2 table T-L; record 0067 item 1 (families G and R); record 0065 item 19 with "Amended by S11".
Role `lint-owner-b`: reports `$S/lint-owner-b-report-<k>.md`, state `$S/lint-owner-b-state.md`, scratch
`$S/lint-owner-b/`. You own `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests, `scripts/viper_tokens/`,
`scripts/testdata/`, `$S/tools/lint_battery.py`. Lint runs with `CERASTES_JOBS=1`. **No Silicon run until the orchestrator
gives you the slot** (three other agents hold the session's three).

**1. The admission (T-L, first row).** Both lints refuse 28 lines of a correct program, the new test
`tests/memory/heap_array_loop_range_maybe_null.c` and its `_wrong` twin (both modes): a guard conjunct
`!((!(((p_a__0 == null) ? 1 : 0) != 0)) && (block_of(p_a__0) == block_of(v_p__3)))` after the token ghost
(`loop_place_guard_problem`, about line 15164). **A correction of report 3's open item: no fix of T-C was built** (T-C landed
on its first row); this is text the base lowering emits today for a range atom under a guard (`a == NULL || owns_range(a, m)`)
beside a heap array in one loop: `heap_arr_range_hit` writes `G_range && block_of(base) == block_of(B)`, G_range the range
atom's own guard. Check that yourself: emit the same file with `$S/frozen/base/cerastes` (no Silicon) and compare the line.
Admit exactly that form, as positive identification: `!(G && block_of(X) == block_of(B))` with X a pointer formal, B the
place's variable, and **G exactly the guard under which the method's `requires` states the range atom over X** (read it from
the `requires`, compare the normalized text; anything else is refused with its own message). Say in the comment why it only
strengthens the place's guard, and which family the rule is in. Tests: the accepted line; refusals: another formal's guard; a
constant guard (`true`, `false`); G negated; G missing where the `requires` has one; X not a formal; `||` for `&&`; B on
neither side. A fixture from the test's real Viper.
Proofs: the base lint as oracle over `$S/base/vpr`, `$S/base/st`, `$S/a1/vpr`, `$S/a1/st`: every file it accepts is accepted;
the only files whose verdict changes are those 4. `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`.

**2. T-L on Part A's real text** (`$S/a1/vpr`, the 38 programs of `$S/lists/va-list.txt`, the new tests, `$S/a1/st`'s changed
cases; the kind-4 lines are in `$S/il-analyst-a/kind4-lines.tsv`): the battery with the new lint; a table by class and line
kind: refused by which rule, or clean. For the clean ones: the read-chain classes are now refused by `lint_cell_place_chains`
(confirm on real text); of the rest one mutant per (class, line kind), each to be run through Silicon against a must-fail
twin of Part A (`tests/memory/negative/heap_array_loop_cell_*`), when you have the slot. Prepare the list of those runs, with
the predicted outcome and why, and hand back with report 1; you are resumed with the slot. A mutant with which a twin verifies
is T-L's third row (a rule, or a stop).
