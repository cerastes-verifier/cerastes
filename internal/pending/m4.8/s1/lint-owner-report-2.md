# lint-owner-2 report: M4.8 session 1, Audit L's S1-S3 and the open item, for Commit 1L

## Verdict
**All four items done; the three should-fix are in the lint, item 4 needs no change.** The rule is silent over `S/p1proof/{vpr,st,vpr-fix}` (26,148 files) and over 204 files of `S/p2-wt/build/vpr`
(the two `ptr_order_member_keeps` files left out), and reports the base's negated statements. The targeted tests pass. **The two suites were not run in full** (yours).

## Items
1. **Index and permission.** Refused only in clause lines now (`requires`, `ensures`, `invariant`, and a method's head). In a body line (`arr[p < q]`, `perm(..)`, `acc(..)`) the order is read like any
   other: it needs its row. p2's text of `i1`, `i2`, `r1`: the whole lint is clean.
2. **Sign of a row's guard.** A row keeps its guard as signed conditions, and each use keeps those that its place in the line states (right of `g &&` / then-arm: `g`; right of `g ||` / else-arm: `!g`;
   right of `g ==>`: `g`). Every condition of the row must be among them. `g1.p2.vpr` with either row dropped is refused (l. 52, l. 56); the four `audit-L/hand/flow_guard_*` are refused.
   New mutation class `rank-row-of-two-dropped` (two rows of the two behind `G` and `!G`: the one nearest before a use is dropped).
3. **A contract's meaning under `!`** is refused in every method line (`_lint_negated`). **One exception: the antecedent of `==>` is not read.** It is needed: the lowering writes
   `true && !(<p <= q as the contract says it>) ==> <row>` for the right side of a `||` in a clause (probes `S/lint2/probes/{g,h}.c`, 23 such lines in `h.vpr`; without the exception right text is refused).
   What it gives up: a wrong meaning that stands ONLY in such a path condition. A negated ordering of integers, a measure, offsets without the two null tests or without the one-block test: allowed (tests).
   Base's text of the 52: 14 lines in 7 tests x 2 modes, each a source `!(..)` of an ordering (the audit's "12" counts statements with its own script, which cuts the path at four steps);
   the 17 self-test files: 11 lines in 8 files; `n1.base.vpr`: 1. Over the audit's 758-file base list: the same 14.
4. **`read_return_unfolds`: no change.** What it takes out is matched as exact text: `if (((x != null) && (perm(loc(member(x, k), 0).v_t) == none)) && (perm(PL(x)) >= write)) {`,
   `unfold acc(PL(x), write)`, `}`, with `x` a formal's or result's name. No ordering can stand in such a line. (The rank rule reads the text after that removal; the report of instance 1 is right that no
   later view touches it.)

## Still not decided by text (as the audit says)
A positive `check` written with a contract's meaning. No file refused by the rule before this change is clean now (105 texts of `audit-L/{hand,mut}` and `audit-P`; 19 more refused: the four guard
texts, one `statement_ST` mutant, the base emissions).

## What ran
- `PointerOrderTests` 37 OK; `RankClassTests`, `VerdictTests`, `LendClassTests`, `GenerationTests` 37 OK; `MemoryModelTests` 48 OK.
- `PointerOrderTests` against the rule as it was before this change: the new refusal and acceptance tests fail (index in a body, sign of the guard, opposite row, the negation tests). One closed-list
  test also failed there, from loading the old copy out of another directory (unrelated).
- `lint_mutate.py`, rank classes, `--scope contracts --max-per-class 2`, over the 52 + 17 and `g1`/`r1`/`i2`: 0 regressions, 0 clean mutants (`S/lint2/mut.log`). The new class made mutants only on `g1`
  (2): none of the 69 files has two rows behind opposite guards.
- The whole lint over `i1 i2 r1 n1 g1` (p2), `g.vpr`, `h.vpr`: clean. Over the Viper of the four untracked tests `ptr_order_member_{dead,param_static}{,_wrong}.c` (8 files, frozen/p2, no Silicon,
  `S/lint2/newtests`): no problem but the tool's "no MANIFEST" line.
- Not run: the two suites in full, `run_selftests.py`, any Silicon run.

## Files
`scripts/lint_viper.py` (the rule of 0088 only, and its docstring paragraph), `scripts/lint_mutate.py`, `scripts/test_lint_viper.py` (9 tests in `PointerOrderTests`),
`scripts/test_lint_mutate.py` (2 tests, the fixture of `RankClassTests` gained a method). Copies of the four as they were: `S/lint2/*.pre`.

## Counsel calls
None.

## Addendum (coordinator's message after the hand-back): a row's names include its guard's
- Done: an assignment or `havoc` of a name of a row's guard ends the row (`_lint_order_method`; docstring; test `test_an_assignment_to_a_name_of_the_guard_ends_the_row`, both sides).
- Rerun: `PointerOrderTests` 38 OK, `RankClassTests` 6 OK; rule silent over `p1proof/{vpr,st,vpr-fix}`, the 204 p2 files, the 8 new-test files and the probes. No full suite.
- **Still open, not built:** a guard that READS MEMORY (`s->f && a < b; s->f = 1; s->f && a < b;`). The emitter writes the read inline (`loc(member(v_s__0, 0), 0).v_int != 0`) and the store as `t__0.v_int := 1`,
  so no name of the guard is assigned: with the second row dropped (`S/lint2/probes/k.vpr` l. 70, copy `S/lint2/k-drop70.vpr`) the rule is still clean. A fail-closed fix: a row whose guard has a field
  read ends at a field store, a method call, `exhale` and `inhale`.
