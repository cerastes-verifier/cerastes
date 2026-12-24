# Audit FL, report 1 (soundness-auditor, S13 session 1, 2026-12-24)

Audited: `scripts/lint_viper.py`, `scripts/lint_mutate.py` and their tests in f08393cee0 (`$S/fl1-wt`) against 6d1f43fef3. [R] = run or read this session, [I] = inferred.

## Verdict: NOT CLEAN, one blocking item
The reader of the nested blocks (`read_fold_block`) is sound: no change to a head, a nested `fold`, a held row, a (C2) row, a link, a predicate, a variable, a place or a statement of a nested block was accepted. The blocking item is the lint-owner's extra widening (`plain_block_site_atoms`), which is not in the record's "The lint".

## Blocking
**FL-1. `lint_viper.py`, `lint_predicates`, `others = [...]` with `plain_block_site_atoms`: a list unit dropped from a `requires` now passes where the base lint refuses it.** [R]
A holder that lost its own unit is read as "the plain block site of another formal" as soon as one other unit stands in the list. A `requires` of a method with a body is G (0067 item 12), so this is not left to `viper_mutate.py`.
Demonstration, `audit-fl/demo/drop.c`: `drop(s, o)`, `requires owns_block(s) && owns_block(o)`, `ensures owns_block(o)`, body `free(s);` (it leaks the list of `s`). The mutated line, `drop_m.vpr:40` (`requires`), after the cells of `p_s__0`:
```
- ... && loc(member(p_s__0, 0), 0).d_ptr_struct_0_node) && (acc(PL_node__0(<s->head>), write) && ((<s->head> != null) ==> acc(lvloc(block_of(<s->head>)).lv, write)))) && ((p_o__1 != null) ...
+ ... && loc(member(p_s__0, 0), 0).d_ptr_struct_0_node) && true) && ((p_o__1 != null) ...
```
| | base lint | audited lint | Silicon |
|---|---|---|---|
| `drop.vpr` (as emitted) | clean | clean | 1 error, the leak row `drop.vpr:95` |
| `drop_m.vpr` (unit dropped) | 4 problems at line 40 | **clean** | **verifies** |

The same mutant on corpus programs: `own_list_unfold_free.c`, `own_list_pair_two_empty_verified.c`, `own_list_call_stack_and_node.c` (base 0 problems unmutated, 4 to 6 mutated; the audited lint 0). A unit dropped from an `ensures` is still refused.
Scope: the encoder does not write this today; what is lost is the backstop. When the dropped unit was the ONLY one of the `requires`, the base lint accepts it too: older, not of this diff.
**Smallest fix**, prototyped in `audit-fl/narrowing.diff` (2 lines): `r` is no plain site when a cell of it has the type of a link to a declared node predicate. [R] It refuses `drop_m.vpr` with the base's 4 problems and keeps clean all 11 emitted files that need the widening (25 sites in the regeneration and the VIR self-test, every cell of them `v_int`). Its cost: a holder with a NON-owning `struct node *` member beside a list is refused, as at the base; no corpus program has one. Not run with it: the test suites and the whole regeneration.
With it: the unit-dropped mutant as a test beside `test_a_plain_block_site_stands_beside_a_list`, and a clause in record 0073 "The lint" (the widening has none).

## Should fix
**FL-2.** `lint-owner-report-1.md` gives the result of `test_lint_mutate.py` (whole) as the literal text `TEST_MUTATE_RESULT`. That run has no stated result; I did not run it.

## Notes
- **FL-3.** A by-value structure member in the plain site (`struct rec { int id; struct in i; }` beside a list) is written by the encoder and refused by the lint (12 problems, `demo/b_nested.c`): a false alarm, older than this diff (base 16), fail-closed, not in the corpus.
- **FL-4.** Inside the plain site the lint accepts an extra cell of a member or type the block has not (`acc(loc(member(r, 9), 0).v_int32)`), the last flag cell's `acc` dropped, and `&& false`. In a method without a list the base accepts these and more (halves, guards, any atom dropped), so a site beside a list is judged more strictly than one alone.

## Accepted mutants that the record leaves to `viper_mutate.py`
2,190 mutants, 108 classes, over 16 programs and fixtures (list, tree at depths 2 and 3, mutual pair, payload, landing, loop entry and back edge, block sites): 89 classes with none accepted [R]. The 19 others:
- **Depth** (another uniform depth up to the cap; past the cap refused): not in the text; no soundness content (item 17).
- **Rows that name no predicate**, dropped, doubled, swapped or `true`: `assert` rows (0067 item 3).
- **Separation rows** dropped from the root AND every level; from some levels only: refused.
- **Map entries of rows** (category or message of a held, separation or block row; the message of a `fold`): the base accepts a held row's changed category at depth 1 too [R]. A nested `fold`'s category, id, a missing or a second entry: refused.

Which must-fail test kills each nested row, by Silicon with ALL nested rows of the kind dropped [R], `audit-fl/kill.txt`:

| Row | Result |
|---|---|
| separation (C2) | killed: `own_deep_call_second_also_site.c` |
| separation of a payload (C2) | killed: `own_deep_payload_record_also_site_call.c`, `..._return.c` |
| value never written (flag) | killed: `own_deep_call_second_unset.c`, `own_deep_entry_second_unset.c` |
| sibling | killed: `own_deep_tree_two_links_below.c` |
| token | killed by new internal errors: `own_deep_join_shared_deep_left.c`, `own_deep_folder_two_items_shared.c`; a shadowed survivor in 4 others (the next cell row gives the same error) |
| payload token | shadowed survivor in `own_deep_payload_second_freed.c` |
| cell permission, offset 0, liveness | in none of the 14 tests run is it the row that fails: **not shown killed** |
| `internal` rows (well-formed pointer, lengths, liveness place, range) | no must-fail test expects one |

The last three lines are for the mutation lane to close or to list with a reason (0067 item 16). No program verified after any of these 14 drops.

## False alarms over the regeneration
- `f1/vpr` 15,632 files and `f1/st` 5,222 files: no problem of any text rule [R]. Both runs exit 1 for one reason, mine: I had not sourced `build/env.sh`, so the token-level check did not run in them.
- Token-level check run apart over the 292 files with nested blocks and the 22 `s13f_*` self-test files: 0 problems [R]. **Not run** over the other files (the lint-owner's `w-vpr` run had it: his claim, not reproduced).

## Also sound
- The cap (8/4/3/2 by the links any reachable node predicate has) is computed as `fold_depth` in `lower.cpp` does [R code].
- Whole fold blocks moved, copied or given another variable (loops, landing, around `l_end` and the leak rows): 87 accepted, all in four single-link programs; the base lint accepts the depth-1 form of every one, so no regression [R].
- `DeepFoldTests` and `DeepClassTests` are not vacuous: each mutant must differ, each class must have at least 5, each refusal is matched by its text [R code]; not run by me.

## What I did against the rules
One Bash call held `cd /` (no effect: absolute paths). For about a minute two verifier runs were live, not one. Lint processes of mine were up to 8 at once (a 4-job lint beside a mutation run of 2 to 4 jobs). None of my processes is left; nothing was written outside `audit-fl/`.
