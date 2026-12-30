# test-mutator-V instance 3: report (M4.8 session 2)

## Verdict
Done. No program with a leak verified on the unmutated tool. 14 new test files (10 must-fail, 4 passing partners), all pass, lint clean over their Viper, headers ok.
One thing needs you: **a verified program makes the Viper lint fail** (pre-existing: the frozen base does the same). It is not in the tree; see "Lint gap".

## The 14 files (under tests/memory/; `run_tests.py -j 1`: 48 passed, 0 failed; lint_viper 28 files clean; --check-headers ok)
Partners (4 new): heap_array_loop_later_clause.c, pred_rec_first_value.c, pred_rec_two_empty_divide.c, heap_handback_kept.c
Must-fail (10, negative/):
- item 1: heap_array_loop_later_clause_overflow_wrong.c, cell_loop_later_clause_overflow_wrong.c, pred_rec_first_value_wrong.c, pred_rec_two_empty_divide_wrong.c, heap_handback_kept_leak_wrong.c
- item 2: owning_global_main_past_end_leak_wrong.c, owning_field_global_main_alias_store_leak_wrong.c, owning_field_global_pointer_main_alias_leak_wrong.c,
  owning_field_global_pointer_main_past_end_leak_wrong.c, owns_block_invariant_cond_site_leak_wrong.c
  (their partners stand already: ptr_step_main_alias_loop.c, owning_field_global_main.c, owning_field_global_pointer_main.c, owns_block_invariant_cond_place.c)
(So 4 new partners and 10 must-fail.) All run in c23 and c++20. `expect:` line numbers I had guessed were set to the `<- here` line before each file's first run; none changed after.

## Item 1
- Each named mutant re-run on the new test's own Viper (HEAD's build), c23 and c++20: 10/10 NOTICED (the error is lost). v3/own.py, own.out.
- **range_bad not added: M's report is wrong there.** The standing negative/heap_array_loop_cell_token_held_about_zero.c already notices the RANGE arm lost on the clause line
  (run: v3/range_partner.py, the mutant verifies; its line 124 is the same text as range_bad's). Its header comment is right.
- Each of these two programs keeps M's constant; the partner sits at the boundary (n + 2147483547).

## Item 2: exemption terms
Guards that hide a real leak when dropped (a test each; 10/10 runs NOTICED, both modes; v3/exm.py, exm.out):
| writer | guard | test |
|---|---|---|
| main's owning global | offset_of == 0 (owner left one past its int through an alias) | owning_global_main_past_end_leak_wrong |
| main's owning leaf of a struct global | held (exm_) | owning_field_global_main_alias_store_leak_wrong |
| owned field behind an owning global pointer | held (exm_) | owning_field_global_pointer_main_alias_leak_wrong |
| same | offset_of == 0 | owning_field_global_pointer_main_past_end_leak_wrong |
| loop's written owns_block site | the user's condition | owns_block_invariant_cond_site_leak_wrong (and the direct form, set aside below) |
Already noticed: main's owning pointer global `held_` (heap_array_alias_global_main_leak); `ensures` site's user guard (item 1's handback).

Guards I hold redundant. Hand assert (v3/wide.py, wide.jsonl): before the row, on the base's Viper, `assert forperm t :: (row with every guard dropped) ==> (row)`, with `X != null` kept in each term;
21 tests, the smallest non-long one of each of the guard shapes: proven in all but heap_array_alias_global_main_leak (the noticed `held_`).
- `ensures` site, offset_of == 0: the atom's own row asserts it before the leak row. `!C` (cover): under C the carrier's term names the same block. Both proven (loop_return_frame_*, owning_cover_*).
- places of a loop: apartness from earlier places (the earlier place's term names the same block) and `kt > none` (the term names the block of the ENTRY value, `hb_`; not held at entry, the body cannot get it). Proven (heap_loop_*, struct_array_*, owning_field_loop_*).
- `X != null` (places, owners, sites): NOT proven by assert (Silicon cannot tell a fresh block from block_of(null), so the assert without the conjunct fails for that reason only). By reading: no token of null's block is ever inhaled, so no held token is PROVABLY that one, which is what exempting needs.
- READING only, no test has the shape and no assert ran: loop owners' `!dup` (same block as an earlier carrier by definition); unmentioned owner's `held_v` (false means the block left; I tried two ways to get it back inside the body, a bodiless `ensures owns_block` and a predicate unfold: both rejected); places' owner apartness `!ad_`.

## Item 2: row writers (one hand mutant = row dropped; base's Viper, c23; v3/rows*.py, rows*.out, sole.jsonl, formall.log)
| writer / form | noticed by |
|---|---|
| predicate_leak_rows, end, plain and list | cell_leaked, own_block_site_rest_dropped |
| predicate_leak_rows, back edge, plain and list | pred_loop_alloc_leak, own_list_loop_backedge_open_drop_rest |
| predicate_leak_rows, second unit, end / back edge | pred_rec_leak_second_null_result / pred_seq_pair_third_null_carried (the first test tried did not notice either) |
| keeps_leak_row, end (kept_end_rows' K2) / back edge | pred_walk_drop_empty / pred_walk_nested_drop |
| kept_end_rows' backstops (wand, wrapper) | NOTHING: dropped together, "same" in 29 of 35 candidates, then I stopped. Record 0077 item 6 says they are "never the only report", so this is redundancy by design; no twin can exist if that holds |
Conditional predicate instances in a contract are rejected (0069 item 4, probed), so predicate rows' `x == ptr` has no guard to lose.

## Lint gap (yours to decide; I changed no script)
A loop whose invariant holds a plain (non-owner) pointer parameter's block under a user condition (`c == 0 || (p == NULL || cerastes_owns_block(p))`) VERIFIES, but lint_viper refuses the back-edge row:
its term `!(c==0) && !(p==null) && p != null && t == tok(p)` has no `offset_of(p) == 0` and matches no loop-carry family ("replaced" admits null guards only). The same on the frozen base binary.
My reading: a lint gap, not a hole (the same method asserts `guard ==> offset_of(p) == 0` before the row and the invariant keeps it). The pair is in v3/lintgap/ (both passed run_tests, its mutant was noticed);
putting it in the tree turns check.sh's "viper lint" red until the lint admits the family or the emitter adds the conjunct.

## Not run
check.sh, the whole suite, viper_mutate.py on the new tests, tests/long. counsel calls: 0. Verifier runs one at a time, through memrun. No process of mine left (stops by stopours.sh); a viper_mutate.py over S/v2/vpr (pid 2383416, not mine) is still running. I changed no tracked file (internal/notes was already modified); nothing staged.
