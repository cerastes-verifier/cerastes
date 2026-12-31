# il-analyst-C5, report 1: question 2234 (S19 session 1)

**Outcome: the text stands (not committed). The lane run of the 8 changed programs is done: 8 of 8 exit 0, C23 and C++20, no internal check.**

## The rule, for record 0086 (one sentence)
Items 3 and 4 give no cap to a lend that keeps the text from before question 668 (record 0075 item 9, "Amended in S16"), and item 4 gives none, in a function that holds a group, to a `reads` atom that the callee does not give back by an unguarded `ensures` atom of its amount.

## Code (`src/vir/lower.cpp`)
- `lent_param` / `keeps_older_text`: `own_param` and `capped` share them; `capped` takes no caps where the older text is kept.
- `gives_back_atom` + one test in `lend_caps` item 4 (it now takes the callee). Names and steps stay.
- `selftest_cases119.inc`: 9 cases: `lend_no_cap_{literal,const_array}(_kept)`, `lend_no_cap_result_kept`, `lend_held_cap_param(_kept)`, `lend_held_result_guarded(_used)`. `unname.py` unchanged.

## Proofs
- Self-test 6239 cases, 0 problems; the 23 `lend_*` cases and the 8 changed `s16c_*` cases pass Silicon (here). **On `a1`, `s16c_alias_if_keep` and `s16c_pred_after_holder_keep` FAIL**: the same defect.
- `between.py` 0 (regeneration 18,053 names; self-test 2,977). `unname.py`: 19,893 programs identical or restored to base, 0 failed (62 new); self-test 0 failed.
- Regeneration `S/c5-regen` against `S/a1/vpr`: **exactly 16 `.vpr` (+16 maps) of the 8 expected programs** (`S/c5-changed.txt`); the item-4 exception changes no file in the tree. The 31 new tests: 62 `.vpr` and 62 maps identical between `a1` and `c5`.
- Lane job `c5-changed` (binary `c5`): 8/8. The two `pred_*_keep` tests give the group's row ("does not give back the share of ...") at the marked line, one error (checked here, both modes).
- `lint_viper.py` 62 files clean; `format.sh --check` clean.

## The item-4 finding (counsel said item 4 needs nothing; it does)
`q = same(p); if (p == kp) keepr(q);` beside `const int K`: base `permission` (2 rows), `a1` and the `older_text` rule alone exit 3, `c5` = base. Probe `S/c5-p/k_item4_w.c`; draft below. Item 4's `live` and range forms are exit 3 on the base already.

## Right programs
- Beside a literal or `const` global, `c5` keeps what `a1` mended: drafts `S/tests-a5/` (E19, E20/E3): base exit 3, `a1` and `c5` verified, twins `permission` at the marked line (both modes).
- **Lost against `a1` (not against the base):** in a holder, a call's result lent for reading to a callee that keeps it, E20's shape (`S/c5-p/heldkeptget_r.c`): base exit 3, `a1` verified, `c5` exit 3.
- Other shares (member and array-member `reads` cell under a predicate and under an alias test, mutable global, second parameter, unfolded predicate beside atoms: refused M8): no case of base `permission` and exit 3. So no widening to `own_param < 0`.

## The two tests for the auditor (nothing changed for them)
Both: base exit 1, `a1` and `c5` exit 0 (c23; c++20 on `c5`). The difference is item 3's cap:
- `call_keeps_owned_result_pin.c`, at `pick(y)`: `mn__2 := (mn__1 < amt_1) ? mn__1 : amt_1`
- `const_stat_struct_lend_live_keep.c`, at `watch(p)` (a `live` atom): `mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0`

## Exit 3 on base and `c5` alike (found by probes; not from Part A; not fixed)
- A wrong keeper under `p == kp` beside a `const` scalar, a `static const` local, a `const` array range (`k_scalar_w`, `k_local_w`, `k_arrrange_w`).
- A right program: `q = same(p); if (p == kp) get(q);` beside `const int K` (`k_item4_r`).
- A right program: beside a literal, `g(a, n, &k)` with `a` a parameter's range: the call is written out, so uncapped (`capr.c`).
- `beside_a_global` of `call_two_given_results.c` with a literal in it (`h_two_lit.c:68`).

## Files
- `S/c5-changed.txt`, `S/c5-changed-tests.txt`, `S/tools/c5_start.sh` (new: `c4_start.sh` for binary `c5`), probes `S/c5-p/`, runner `S/c5-run.sh`.
- Drafts `S/tests-a5/memory/`: `call_lend_local_range_cell_literal.c`, `call_two_given_results_literal.c`; `negative/`: `..._literal_kept.c`, `..._literal_destroyed_twice.c`, `call_result_reads_kept_held.c` (item 4; two errors, two `expect:` lines; its `twin:` names the two-results draft). The twins' `twin:` headers dangle until the drafts are in `tests/`.

## Not run
Refusal and rejection-text runs (no rejection code touched); mutants; `tests/` as a whole; the rest of the self-test on Silicon; the Opus re-read counsel asks for. No counsel call of my own.
