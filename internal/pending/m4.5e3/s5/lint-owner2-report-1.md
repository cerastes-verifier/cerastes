# lint-owner2 report 1 (M4.5e3 session 5, phase B, the lint's rules for Part A1)

W = the worktree m4.5e3; S = W/build/m4.5e3/s5; A = S/a1-wt. All edits in A/scripts; no commit. Verifier runs: 0 of my 1. `counsel` calls: 0. No permission denied. No process left.

## Built (lint_viper.py)
- **R1** `_global_object_receiver`, `one_slot_globals`: in a method's `requires`, `ensures`, `invariant` and loop-prior quantifiers, a binder-free read `loc(GB_g(), 0)` or a member chain over it is admitted, `GB_g` declared with
  `len == 1`. Ends the second older false refusal (element 0 of a global structure's member array, `d_lintfa.c`). Arrays keep `_block_receiver_ok`.
- **R2** `method_global_cells`: a member array's `f__wf` framing row may list `loc(GB_g(), 0) == SLOT` (the cell first, the clause's guard), where the method holds that cell's row. Ends F4.
- **R3** `lint_check_bound_locals`: a `check`'s `Int`/`Bool` temporary on a quantifier row is assigned once; every read of its value has `perm(L.v_T) > none` and `L.d_T` before it, unguarded or under conditions the value's own
  structure implies (`?:` arms, right operand of `&&`/`||`/`==>`); no heap change up to the last row; used only on quantifier `assert`s, one of them the fact; no antecedent reads L again. No `G ? R : d` special case.
  il-analyst-l2's refused text (`order.c23.vpr` line 307) is accepted.
- **R4** `lint_loop_scalar_reads`: a loop clause's quantifier that reads a binder-free location has its own flag line since the clause before it; where the read stands behind a test of its own place, both framing runs hold a
  `permission` row whose final conclusion names it.
- **R5** `lint_scalar_read_chains`: a binder-free chain whose test speaks of places tests its own location, reads one location and field in every arm, ends in the dummy; two chains over one location on a line agree.
- **1987**: nothing built; one listed test (`..._a_count_through_a_loaded_pointer_is_refused`).

## Departures from S/lint-owner/rules.md (for your eye)
1. R4 asks the rows only behind a framing test: a local named array's `a[j]` sits behind a bound test alone and has no row (corpus `fql_max_index_local`, refused before narrowing).
2. R4 reads a row's FINAL conclusion: a class row's antecedent reads the count, so it cannot stand for the count's own row.
3. R4 asks only of locations in the lowering's printed names (`<name>__<n>`): four subtests of `UserQuantifierTermTests` hand-write invariant lines over `v_q`, `v_n` with no flag line and expect them clean. I narrowed the
   rule instead of editing those tests. If you prefer the tests to gain flag lines, the one `continue` goes.
4. R5 reads tests through `||` too (a `p->y` chain at a `requires` of `leaf_loop_arrow`).

## Battery, twins, fixtures
- 14 classes `fq-arg-*` (lint_mutate.py); over the five arg fixtures and three further real programs (glob, two, gd), 0 mutants lint clean after the fixes.
- `QuantifierArgumentReadTests`: 15 tests. Fixtures `testdata/fq/arg_{global,check,check_global,loop,guard}` (byte-equal to what A's build writes now).
- `test_lint_mutate.FqClassTests`: the `fq-arg-*` classes have a test of their own over `ARG_FILES`; the class count pin is 65. The older classes are not asked of the arg fixtures: over them two dropped rows of `arg_loop`
  (lines 138, 187: the measure's framing row, repeated by other rows; HEAD's lint passes them too) and `arg_check`'s leaf table dropped (a binder-free `check` read needs no table) lint clean.

## Seen
- Lint clean: A's self-test files with a quantifier (577, 6,089 cases, self-test 0 problems); m3-v0's quantifier files (1,826; 630 loop files again after R4); 573 files with a scalar temporary; il-analyst-l2's probes,
  mutator-tests2's 15 draft programs, mutator-ts's 12 programs, my own glob/two/gd/arg_guard. R5 also measured over 1,826 files: 0.
  The corpus runs predate the last R5 widening (re-measured alone: 0 over 1,861) and the R4 narrowing (which only admits more). The m3-v0 runs (not the self-test's) also predate R3's rewrite to path conditions; m3-v0
  holds no `check`-bound local (the form is new).
- Test runs: 33 related classes of test_lint_viper (quantifier, leaf, loop, part C, global and member array): 322 + 112 tests OK. `FqClassTests`' older classes over the older files: no survivor in a three-part run of the same
  mutants by `battery.py`; the unittest itself was stopped by me when the code moved, so it has NOT run whole on the final file.
- NOT RUN: the whole suites `test_lint_viper` and `test_lint_mutate` (your word; `S/tools/lint_shards.py`, 4 shards), `test_viper_tokens`.

## For the orchestrator
- **A third older false refusal (HEAD's lint, no quantifier; not fixed, not mine to widen unasked):** `int gcnt; struct stack gs;` (a scalar global declared before a structure global with a member array) and a contract
  that reads both: "the rows of `GB_gcnt__0` ... are read under a structure type's table, and no type witness entry names it" (question 380's measure takes the facts row's first receiver; only `program_start`'s is left out
  in an untagged file). Fail-closed, check.sh only. A new test with those two globals in that order turns the lint stage red: tell the test-mutators to declare the structure first, or give me the fix.
- **Text for record 0082 item 11 (two sentences):** "(6, Part A1) A count read from memory: a `check` binds it to a local assigned once by reads whose permission and flag rows stand before it under no condition the value
  does not imply, with no statement changing the heap up to the rows that use it and no antecedent reading the location again; a loop's quantified clause that reads a location no binder names has its own flag line since the
  clause before it and, where the read stands behind a test of its own place, a `permission` row concluding on it in each framing run, and every such chain reads one location and ends in the dummy. Not seen: that the
  argument is the right read or of the right state (the `f__wf` ghost; contract, call and return rows), that a framing row's tests are the right places, a local named array's `a[j]` without rows, and the flag line and
  framing rows of a binder-free read in a plain clause."
- Limits L1 to L5 need their carriers: `S/lint-owner2/carriers.md` (programs in words).
