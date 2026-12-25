# test-mutator-b, report 2: the K, C and KEEPS drafts at the record's filed text (S14 session 1)

**Outcome: the drafts are brought to the text of `rec/0077-draft.md`; nothing is in `$W/tests` (Step 1's files aside). The kept-walk runs are NOT RUN: at 00:51Z no state file or report of il-analyst-l-b says a build verifies `a1_last` (his `bin/cerastes` is dated 00:50Z).** One sentence of record item 8 is wrong about the reader (decision 1).

| Set | Positives | Must-fail | Checked [R] |
|---|---|---|---|
| K (Commit 1), `test-mutator/K/` | 34 | 59 | 103 headers of K and C parse, 0 bad (`hdr.py`); every positive of K and C is the `twin:` of an `error` test (`test-mutator-b/twins.py`); the new files compile natively (gcc, g++, clang, clang++) |
| C (Commit 2), `test-mutator/C/` | 5 | 5 | unchanged from test-mutator's report 2 |
| KEEPS (2b), `test-mutator/KEEPS/` | 0 | 29 | **29 of 29, both modes, match** (category, tag, line) on edg-backend-b's reader build (front end only, the `silicon_timeout` hook; binary copied, sha256 0729208a...) |

## Decisions for the orchestrator
1. **Record item 8: `return h;` inside the walk is not `lifetime`.** A loop that uses a pointer variable which is no argument of an instance of its invariant is refused (record 0070 item 11): `rejected cerastes-unsupported_statement` at the loop, run on the frozen base [R]; the same code stands in `il-analyst-l-b-wt/src/backend/encode.cpp:40342` [R], so his tree keeps it unless he changes the reader. The pin `own_walk_limit_return_head_inside.c` is drafted as the refusal; its mended positive (`break`, return after) stands. Proposed text: "`return h;` inside the walk is refused at the loop (0070 item 11)".
2. `pred_keeps_reject_not_built.c` (R1) is still lifted by Part F, so committing it means an `expect:` change in session 2. Recommendation unchanged: do not commit it (the self-test holds R1's text).

## What changed in K [R]
- **Two nodes in one iteration** (`two_per_iteration`, `two_before_break`, `two_before_return`, `in_walk_two_below`, `nested_twice_two`, `same_cursor_two`, `tree_two_down`, `inner_walk_return_two`): `Pins:` now name the link row. These are the link row's twins. `child_payload_unset`: `leak` is item 5's word, no longer a guess. The give-back notes cite item 7's place rule (their lines already agreed with it).
- **The cleared link** (question 1416), positive `own_walk_saved_next` (the `v = x` form):
  - `limit_cut_by_address`: `leak` at the loop's brace and `permission` at the function's closing brace. Run on the frozen base, c23 and c++20: exact.
  - `limit_cut_spare_empty` (a walk over a NULL local in front): the same two. The frozen base gives a third, `leak` at the inner walk's brace (the inner loop is an ordinary one today); the draft expects two, since the inner walk is kept. That third line is the only difference of the run [R]; the two-error outcome is [I] until a build.
  - `limit_store_alias` (`pp = &n->next; *pp = NULL;`): the same two errors; base run exact.
  - Whole-structure store: the front end does not take it for a node (`*n = *m`, `*n = (struct node){...}`: `unsupported_expression`; a named local: `unsupported_declaration`; record 0071 item 3). No new pin: `own_list_reject_copy.c` holds the refusal.
- **Item 8:** `limit_insert_if_not_found` (`permission` at the insert; [I] until a build) beside `own_walk_found_then_insert`; `limit_return_head_inside` (above) beside `own_walk_return_after_break`, whose `error` twin is `return_after_break_post` (`postcondition`, since a `rejected` twin does not count).
- **`pp = &(*pp)->next`:** no existing test; `limit_link_pointer` (over `&n->next` with the list invariant): `unsupported_statement` at the loop, front end run [R].

## KEEPS
- Added from item 11's list: `old_local` (`cerastes_old_value` of a local), `side_effect` (`rejected cerastes-annotation_side_effect`: the annotation front end's own refusal), `reads_addressed_local`.
- `whole_check` and `whole_contract` lost their `CERASTES_KEEPS`: a right clause is refused too until Part F, so each had a second error that session 2 would have had to remove.
- `address_cursor`: the line moved to the invariant (0070 item 10's refusal comes first). `do_while`: the guess note is gone, the reader's text is met.

## Still a guess or not run
- Every kept-walk `error` outcome. Guesses as in report 2 of test-mutator: `handover_lent`, `head_read_lent`, `cycle_after`, `cycle_then_loop`, `break_payload_unset`, `limit_second_from_cursor`, `for_step_null`.
- Table T-P's four for il-analyst-l-b: `K/tests/memory/own_walk_last.c`, `own_walk_tree_search.c`, `own_walk_tree_left_value.c`, `K/tests/memory/negative/own_walk_two_per_iteration.c` (`leak`, now at the link row).
- Item 9's listed limit (exit 3): no test, as the record says. `viper_mutate.py`: not run.

## Next, on the word that the build stands
Copy his three binaries, run K once in both modes (186 runs; 4 here or 8 on the old computer), fix guessed lines of the new drafts only, then report 3.

## Counsel calls: none. Processes: none left.
