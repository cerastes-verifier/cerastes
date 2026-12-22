# lint-owner report 2 (S16 s1, phase 2): T-L on lane A

**Outcome.** Lane A has blocking mutants: a must-fail twin verifies with `(C)` or `(false)` in the place of `!(C)`, on the
contract side (`owning_param_nobody_carried_drop`) and on the return rows (`owning_cover_body_carried_freed`). The contract
side now has a lint rule that refuses them. The return rows have none: I recommend the twin and `viper_mutate.py` carry
them (record 0067). **That is a decision for you.** Separately, the base lint refused 10 lines of lane A's own new tests and
self-test cases (8 in four C tests, 2 in `s16a_body_two_atoms`), which would have failed `check.sh`; both are older false
refusals and are fixed. Lane B is not started.

`S` = `build/s16/s1`; `L` = `S/lint-owner-2`. [R] = read in code or output of this session.

## 1. Base lint (`47dbeef2` lint) over a1's changed and new files [R]
- 5 changed programs and 3 changed self-test cases: clean.
- Refused: `owning_cover_mixed_nobody{,_leak}.c`, `owning_param_nobody_leaf{,_leak}.c` (line 49, both modes): "the pointer's
  well-formedness is not written as the emitter writes it". Cause: a leaf cover's `*r` is a conditional pointer; the printer
  writes `(c?a:b) == null` but `block_of(c?a:b)`. Lane A is the first to keep such a clause in a bodiless contract.
- Refused: `s16a_body_two_atoms` (lines 83, 150): "the method holds no group". Cause: a return's share sum
  `perm(..) - ((none + T0) + T1)` of `amt_N` shares is read as a held group's lend. Older: a C program with two `static`
  structures gives the same on the base binary (`L/a/basegen/two.c.c23.vpr`).
- After the fixes: a1's 90 `.vpr` (only the no-MANIFEST line of a partial directory) and 15 self-test files are clean.

## 2. Battery and Silicon
Battery (`cover`), c23, 34 inputs, base lint: **every mutant lints clean** (body rows 249+14 per form, contract 10+3).
`L/a/bat/*/results.tsv`. Silicon: 31 runs (8 controls, 23 mutants), one at a time under `lane-c.slot`, `L/a/sil.log`. All 8
controls report errors.

| mutant (block guard `!(C)`) | twin | base lint | Silicon | lint now |
|---|---|---|---|---|
| contract, dropped | nobody_carried_drop, mixed_nobody_leak, wf_two_fields | clean | errors | refused |
| contract, `(C)` / `false` | **nobody_carried_drop** | clean | **VERIFIED** | refused |
| contract, `(C)` / `false` | mixed_nobody_leak, wf_two_fields | clean | errors | refused (both) |
| return rows, dropped | mixed_body_interior, body_carried_leak, body_carried_freed | clean | errors | clean |
| return rows, `(C)` / `false` | **body_carried_freed** | clean | **VERIFIED** | clean |
| return rows, `(C)` / `false` | mixed_body_interior, body_carried_leak, field_cover_fresh_leak, static_return_free | clean | errors | clean |
| return rows, another cover | mixed_body_interior | clean | errors | clean |

Survivors (lint clean, no must-fail twin verifies): return rows dropped; the mixed leak row's
exemption without `!C` (only in the body `-all` mutants; I believe it redundant, since where C holds the carrier has
already consumed that token [I, not run alone]).

**The uncarried clause turned back into `true`** (and its rows into `false`): that is the base's own text, so no text rule
can refuse it; it needs the type of `*r`. `owning_param_nobody_leak.c` is its twin (the base verifies it: T-A's probes,
not rerun by me).

## 3. The contract rule (`lint_cover_guards`, `cover_guard_problems`)
**The rule I proposed in report 1 was wrong**: `owning_param_nobody_free.c` (no carrier) has the output's cells under
`!(C)` and the block clause under none, correctly. Built instead, from the carriers: in a method without a body, where the
`ensures` holds, for a disjunct `res == E` of the cover, a block clause of the same pointer read from `E` under null tests
only, the block clause of the pointer read from `res` stands directly under exactly `!(C)`, C the disjuncts so carried. A
pointer with no carrier is not judged.
- Sweep: base and a1 regenerations with self-tests, 35,400 files, 299 bodiless methods read, 50 with a covered output,
  **0 problems** [R] (`L/fix/sweep.py`).
- It refuses dropped, `(C)`, `false` and another cover on `carried`, `wf_two_fields` and the mixed pair.
- It does not judge: the cells' own cover (a base row), an output object other than `res` (an out-parameter), a body.
- It re-reads what `closure_cover` decides, which 0067 item 3 would not do for a new row rule; that freeze is parked, not in
  effect. Drop the hunk if you would rather the twins carry the contract side too.

## 4. The return rows: no rule
They are `assert` rows no lint rule reads. Positive identification would need the rows of one block picked out from the
other asserts and C rebuilt from a contract that states `true` when every term carries. **The twin carries it**:
`owning_cover_body_carried_freed.c` fails in the suite (verified instead of `permission`) under either bad guard, and
`viper_mutate.py` (test-mutator-a, step 3) should be run on it. Under T-L's wording this is "a rule, or a stop": please
record which.

## 5. Diff (for Audit L; uncommitted in the s16 worktree)
- `scripts/lint_viper.py`: `_paren_conditional_args`; `_lend_share_sum` (+ `LEND_SHARE_TERM_RE`); `cover_guard_problems`,
  `lint_cover_guards` and helpers.
- `scripts/lint_mutate.py`: classes `s16-cond-wf-regrouped`, `s16-share-held`, `s16-cover-{dropped,positive,false}`.
- `scripts/test_lint_viper.py`: `S16ConditionalPointerTests`, `S16ReturnShareSumTests`, `S16CoverGuardTests` (each with
  an ablation). `scripts/test_lint_mutate.py`: `S16ClassTests`. No existing test edited.
- `scripts/testdata/s16/`: 4 real `.vpr` + maps.
- Pre-change copies: `L/fix/*.orig.py`.

## 6. Test scripts
[R] On the final lint: `test_lint_viper.py` 2614 tests OK (1710 s); `test_lint_mutate.py` 104 tests OK (331 s). `test_viper_tokens` not
run (unchanged). `L/test_rc.log`.

Runs: 31 Silicon runs (limit 40). No process of mine is left.
