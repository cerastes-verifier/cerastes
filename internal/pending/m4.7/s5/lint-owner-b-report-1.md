# lint-owner-b report 1: Part R's lint (2026-12-23T15:24Z)

## Outcome
Built, tested, suites green. Every Part R pre-registered test that the front end accepts lints clean with the latest `build/cerastes` (397 files of `memory/` in both modes, 131 negatives in C23) [R].
The one thing that still fails the lint is a self-test case in a file that is not mine (action 1). Not run: Silicon, `run_tests.py`, the harness self-test.

## For the orchestrator
1. **Action (il-analyst-b's file), needed before `check.sh`:** `src/viper/selftest_cases83.inc:265` tags `calloc` as `vlibc: calloc returns NULL or one new zeroed block`, no typed view, so the lint refuses
   `fnptr_arr_member_heap{,_wrong,_untested}.vpr` [R]. Make it `vlibc: calloc returns NULL or one new block; typed view: one struct box, decision 0047`; with that text substituted the three lint clean [R].
2. **Review: I widened the lint for shapes it refused before this work with plain integers too** (lint only, no Viper change; each has a test; revert if unwanted):
   - a `const` table read in a contract, at a constant index, in the row a call asserts (`fnptr_const_tab_contract_read`, verified; same refusal for `static int const table[3]`, probe `lint-owner-b/probe/memory/ct_int.c`);
   - `cerastes_live(s)` of a structure holding an array of structures (`fnptr_tab_grant_nested_nothing`; probe `probe/memory/nest_int.c`);
   - unknown globals (no `main`): an array of structures with a `bool` leaf (probes `probe4/`); the same exception now covers function-pointer leaves.
3. **Not fixed, no test needs it** (integers too, at HEAD): a `static` array of structures whose element structure no allocation declares, beside a `static` structure with an array member, is refused as
   "its type witness entry names `struct_0_cmd`, which no `alloc_struct_0_cmd` method declares" (`probe/int_z.c`). My recommendation: leave it, note it for M8.
4. **Two existing lint unit tests replaced**: they asserted the refusal the briefing removes (`FnCellValueTests` "no quantified permission over the cells' fields", `FnCellUnitTests` "an array of function
   pointers is refused"; the fixture `q76_cells/arrayed.vpr` now lints clean). No `expect:` line touched.
5. The predecessor's open finding (mixed routed read, `lint-owner-report-1.md`) is untouched.
6. Seen in passing, not mine: the front end rejects `fnptr_const_tab_two_types`, `fnptr_result_parameter`, `fnptr_tab_grant_type_nothing`, `fnptr_tab_range_decay` (verified) and the negatives
   `fnptr_const_tab_two_types_plain`, `fnptr_tab_unsequenced` (both modes) [R: `lint-owner-b/regen-last.log`]; for those the outcome may be the expected rejection or a mismatch, I did not check.

## What the lint accepts for an element
- Permission rows: the existing quantified-row shapes (arrays, matrices, ranges, blocks); no rule of its own.
- Two rows where an integer element has three: a typed view's array leaf, and no value row at all for an unknown global's leaf.
- A `const` table as a read-only block: values null or positive; holders' rows byte for byte `program_start`'s. That a number has a dispatcher branch is `lint_fnptr_values`' (where the value flows to one).
- A lowering's quantified row (`forall k`, `forall k, j`) that reads a value: `== 0` in `program_start`, a `zero_arr_` contract or a read-only group; a loop invariant's frame `R.v_fn == old[l](R.v_fn)`.
- Under a user's quantifier (`forall q0`, contract, invariant, `check`): compared with null or another element.

## What it refuses
A range or an order anywhere (method without a body, `program_start`, loop row, typed view); any other value fact in a quantified row (null invented outside the zero fills, equality with another element
or a number); a function's number or a name under a user's quantifier; a predicate with a quantified permission over an `fn_` field; a function or domain that reads one; a negative value in a `const` table.

## Limits
- Outside a quantifier a comparison with a function's number is a user's contract (`table[0] == inc`): a lowering that wrote its own in a method without a body would pass.
- Unchanged from before: a fact on a `K` result nobody uses, and on a ghost formal `hv_..`, is not seen.
- Function bodies reading an element: none emitted (the quantifier's `pure` function is inlined), so they stay refused.

## Mutants and suites [R]
- New classes `fn-elem-range`, `fn-elem-fact`, `fn-table-literal` (your four are among them: under a quantifier, a loop's rows, a `program_start` row, one holder's literal). Over `testdata/q76_elems/`
  (28 units): 362 + 112 + 16 mutants, scope `contracts`, every one refused.
- `test_lint_viper` 6 shards, 2,818 tests OK (2,804 + 14); `test_lint_mutate` 125 OK; `test_viper_tokens` (with `base0/vpr`) 121 OK. Logs `lint-owner-b/final/`.
- Corpus: `base0/vpr` + `base0/st` (19,296) and the 222 `fnptr_*` self-test files: only the three files of action 1.

## Files (for your `git add`)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/q76_elems/` (new, 56 files). No process of mine is left (a `regen_vpr.py` into `$S/c6` is running: not mine).
