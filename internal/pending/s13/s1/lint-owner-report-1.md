# lint-owner report 1 (S13 session 1): the lint of Part F, after Audit FL and Audit F's B1

## Outcome
The lint accepts record 0073 item 17's emitted form (with B1) and refuses changes of it. FL-1 is fixed, FL-4 tightened. [R] = run or read this session.

| Check, on the final lint | Result |
|---|---|
| `python3 scripts/test_lint_viper.py` (whole) | Ran 2920, OK (2576 s under load; `lint-owner/test_lint_viper.log`) |
| `python3 scripts/test_lint_mutate.py` (whole) | Ran 138, OK (1510 s under load; `lint-owner/test_lint_mutate.log`) |
| `lint_viper.py -j 4` over `f1/vpr` (encoder BEFORE B1) | 15632 files clean, token-level check on (`lint-owner/f1-lint.txt`); this run has the FL-1/FL-4 rule, not B1's, which the encoder of `f1` does not have |
| the 20 files of `f1/vpr` with payload nodes and nested blocks, emitted again by a binary with B1 (`lint-owner/regen-b1.sh`) | 20 files clean |
| `DeepFoldTests` / `DeepClassTests` | 21 OK / 3 OK |
| 9 `deep_*` fixtures, `il-analyst/rows/f/*.vpr`, `audit-fl/demo/{drop,beside,plain}.vpr` | clean; `drop_m.vpr` 4 problems, as at the base |

Earlier runs, on the lint before these fixes: `base/vpr` 15534 files clean; `il-analyst/w-vpr` 15534 files clean (196 with nested blocks, 812 nested heads); `test_viper_tokens.py` on the final lint: 121 OK (1 skipped).
`run_selftests.py` was not run (it rebuilds `build/`).

## Audit FL
- **FL-1, fixed** [R]: `names_node_link_cell`; a root whose cell has the type of a link to a declared node predicate is no plain site. Tests: `test_a_holder_that_lost_its_unit_is_no_plain_block_site`, mutant class `list-unit-dropped`. Cost, as the auditor said: a holder with a NON-owning `struct node *` member beside a list is refused, as at the base.
- **FL-2**: this report's results are filled.
- **FL-4, tightened in part** [R]: the plain site's cells must be value-and-flag pairs of one type, and a member's cell must be of a member whose length the site states (`test_the_plain_block_sites_cells_are_values_with_their_flags_of_members_it_states`). Left: `&& false` (a pure conjunct; the lint judges no pure conjunct of such a clause) and a wrong type given to both halves (the lint has no table of structures).
- **FL-3**: unchanged (a false alarm older than this diff, fail-closed).

## Audit F B1
The (C2, payloads) rows are now required at every level of a block with nested blocks, the root included, and refused anywhere else (`read_fold_block`). I require them rather than leave them to the mutation lane. `deep_payload_d2` was remade with the new binary; `deep_sites_d2` has no payload and came out byte for byte, as did the other seven.

## For the orchestrator
- `test_lint_mutate.py`'s first whole run had one failure, mine: my classes stood after the `lend-*` ones, which an existing test requires to be last. I moved my classes; the test is unchanged.
- The record clause you named for "The lint" is what the code does now: "the plain block site of another parameter or result, whose structure has no pointer to a node, may stand beside the units".
- No difference found between the record and the emitted text.
- The whole corpus has not been linted on a B1 regeneration: `f1/vpr` predates it, and the final lint REFUSES the old form of those 20 files by design. The full check (or a new regeneration) covers it.

## What changed
- `scripts/lint_viper.py`: `link_path`; `fold_depth_cap`; `read_fold_block`; `separation_runs`/`separation_sites`; `lint_list_separation`; the recursive `landing_statement_problem`; the map entry of `fold`/`unfold` over a link path; `PredShape.payload_members`; `plain_block_site_atoms`; `names_node_link_cell`.
- `scripts/lint_mutate.py`: ten classes (nine `deep-*`, `list-unit-dropped`), placed before the landing classes so that `LEND_CLASSES` stays last (an existing test pins that).
- `scripts/test_lint_viper.py` (`DeepFoldTests`, 21), `scripts/test_lint_mutate.py` (`DeepClassTests`, 3; about 110 s).
- New, untracked: `scripts/testdata/predicates/deep_{list_d2,list_d3,tree_d2,tree_d3,mutual_d2,landing_d2,loop_d2,sites_d2,payload_d2}.{c,vpr,vpr.map}`, the emitter's output (`lint-owner/regen.sh`).

## Not checked by the lint (the mutation lane's, `viper_mutate.py`)
- The depth (`open_nodes(f)` is not in the text): a one-link hand-over with all nested blocks removed is the depth-1 form and passes.
- Rows that name no predicate: block, liveness, sibling and payload rows.
- A block site's separation rows removed from the root and from every level together (from some only: refused). Where the root's are gone for every site, no payload separation row is expected either.
- Message texts, and the category of the separation and held rows' map entries.

## For Part V
`link_path` is shared and reads any depth. Item 18's `if` is not built: the `if` rule of `lint_list_blocks` refuses it today.

## Processes
All mine are stopped. I killed, by process group, my own runs only: the suites and one `lint_mutate.py` run that a change had made stale or that were too slow. Nothing of M4.7's was touched.
