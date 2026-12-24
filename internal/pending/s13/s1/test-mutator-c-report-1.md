# test-mutator-c report 1 (S13 session 1): mutation lane over Part F's nested rows (item 17)

**Outcome.** No nested row kind is left without either a must-fail test that kills it or a reason. Before this lane, 7 non-internal kinds were the failing row in no must-fail test (node cell, node liveness, node offset 0, payload liveness, payload value never written, payload cell, payload offset 0). Four new twins close four of them (node cell, node liveness, payload liveness, payload value never written). The two offset rows and the payload cell row have a reason below, and so has the payload token row (a must-fail test makes it fail, but dropping it alone changes nothing). Nothing found speaks against Commit 1. `$W/tests` untouched.
Binary: `$S/frozen/f2`; Viper: a copy of `$S/f2/vpr`; `--new-vs $S/base/vpr`; modes: C23 for the mutants, C23 and C++20 for the new twins. Lane 17:48Z to 18:30Z, at most 5 runs at a time, all through `memrun`; no process of mine left.

## What ran, and what it does not cover
- [R] Count first (`count.py`): `--rows expected` over the 36 negatives gives 2387 mutants (assert-dropped 1277, guard-true 1050, conjunct-dropped 60); 1250 of them in nested blocks. Too many for 60 minutes. **Instead of `--max-per-class`** (a random cap would miss the few rows that matter) I narrowed by row:
  1. `base.py`: one Silicon run per negative (36), recording which rows fail.
  2. `peel.py`: for each of the 22 tests with a failing nested row, the tool's own single mutant of it (assert-dropped; no conjunct-dropped mutant exists there), all nested rows of its kind dropped, and "drop the failing rows, run again" until the errors differ.
  3. `tool_nested.py` (the tool's `main()` with `check_rows` narrowed to nested blocks; `scripts/viper_mutate.py` not edited: it cannot select nested rows itself) on 7 tests: `call_second_unset`, `backedge_second_released`, `entry_link_dangling`, `payload_second_freed`, `payload_record_also_site_call`, `join_shared_deep_left`, `folder_two_items_shared`: 242 mutants.
  4. The new twins, the same single mutants (`twins.py`).
- **Not run:** single mutants of the PASSING nested rows of the other tests; `--rows all`; root-level rows (not item 17's); the new twins through `run_tests.py` (one runner per machine; M4.7's was live). `own_deep_limit_plain_pointer_beside_list` was added after the f2 regeneration: I regenerated its Viper with the f2 binary.
- [I] A passing row's drop cannot lose an expected error, but it CAN add one: of 114 passing assert-dropped mutants one did (`entry_link_dangling`, nested liveness row at the loop's entry, level 2: a `leak@L33` appears). The assert steers Silicon there. It fails closed; no soundness content.

## Tool results (the 7 tests) [R: `tool.log`, `tool.jsonl`, `owed.md`]
| class | rows that fail in the base | rows that pass |
|---|---|---|
| assert-dropped (121) | 2 lost, 2 new, 3 survive (shadowed) | 1 new (above), 113 survive |
| guard-true (121) | 7 survive | 114 survive |

`owed.md`: 41 "new, unkilled" shape groups (it sees 7 tests only). All are covered below: every guard-true group is an equivalent mutant; every assert-dropped group is a kind that another test or a new twin kills, or one with a reason.

**guard-true, one reason for all:** the nested block's head already holds `V != null` (`... && (V != null)) && (perm(Q(V)) < write)`, e.g. line 224 of `call_second_also_site`'s Viper), and the rows' first guard is that same `V != null`. Replacing it by `true` changes nothing. (The payload rows keep their second guard.)

## The table (assert-dropped; level 2 = first nested block)
| row kind | killed by (level, place) | or survivor, with its reason |
|---|---|---|
| separation (C2) | `call_second_also_site` (2, call), `push_given_node_kept` (2, return) | |
| payload separation (C2) | `payload_record_also_site_call` (2, call), `..._return` (2, return) | |
| value never written | `call_second_unset` (2, call), `entry_second_unset` (2, entry), `create_second_unset`, `folder_wrap_size_unset` (2, return), `chain_in_main_first_unset` (3, call) | |
| held | `rotate_left_cycle`, `swap_cycle` (2, return), `limit_cap_nine` (8, call) | |
| sibling | `tree_two_links_below` (2, return) | |
| block token | `join_shared_deep_left` (2, return), `folder_two_items_shared` (3, return), both by a new internal error | shadowed by the cell row behind it in `call_second_freed` (call), `backedge_second_released` (edge), `entry_link_dangling` (entry), `return_second_freed`, `loop_return_second_released`, `tree_third_freed` |
| cell permission | **NEW twin** `own_deep_second_cell_given` (2, return) | |
| link liveness | **NEW twin** `own_deep_third_live_taken` (2, return) | |
| payload liveness | **NEW twin** `own_deep_payload_live_taken` (2, return) | |
| payload value never written | **NEW twin** `own_deep_payload_second_unset` (2, return) | |
| offset 0 (node) | none | every store into an `owning` member is checked ("receives a pointer that is not the start of a block the function holds", `lower.cpp` 5633, 5775, 5958 [R]; that this covers every store is [I]); a block site requires offset 0; `n->next = m + 1` is refused (`#cerastes-unsupported_expression`, M4.8) [R] |
| offset 0 (payload) | none | the same store check. [R `offset.py`] on `aux/own_deep_payload_past_end.c`: the store row fails first (L25); with it dropped, the nested offset row fails at the return; dropping that too gives an internal error. So it is a second line behind the store check |
| payload token | none | shadowed: what takes a record's token takes its liveness too, and the liveness row behind gives the same `permission`. [R] `payload_second_freed`: drop token: same (liveness fails); + liveness: same (cell); + cell: lost. The same with a record shared by two nodes (`aux/own_deep_third_record_shared.c`, not proposed: it kills nothing alone) |
| payload cell | none | shadowed: a `cerastes_owns` atom takes a part of the liveness with the cell (`acc(lvloc(..).lv, amt_0)` in `take_value`'s requires [R]), so the liveness row before it fails first; behind it the flag row reads the same cell. [R] `aux/own_deep_payload_cell_given.c`: drop liveness: same (cell fails); drop both: lost. That no other program separates them is [I] |
| `internal` rows (well-formed pointer, liveness place, lengths, range) | none | a must-fail test cannot expect an internal error |

**Levels 3 to 8 and places.** [R] One emitter, `fold_on_demand` (`lower.cpp:10799`), with three callers: call (11251), return and its landing (11363), loop entry and back edge (35688); it recurses for the depth. So a kind killed at level 2 and at one place exercises the code of the others; the separation sites come from the caller and are killed at both call and return. Levels without a killer of their own (cell, liveness, sibling, held at 3 to 7, ...) rest on this reason [I].

**For record 0073 "As built" (draft sentence):** "Nested rows with no twin that fails alone: the offset-0 rows (the store check stands in front), the payload's block and cell rows (its liveness row fails with them, same category), and the `internal` rows."

## The four twins (drafts `$S/test-mutator-c/F/tests/memory/negative/`, generator `gen.py`; land with Commit 2 or 3)
| file | expect | twin of | drop of its row |
|---|---|---|---|
| `own_deep_second_cell_given.c` | permission L33 | `own_list_fold_two_deep_missing.c` | cell: expected error lost |
| `own_deep_third_live_taken.c` | permission L36 | the same | liveness: lost |
| `own_deep_payload_live_taken.c` | permission L34 | `own_deep_payload_second.c` | payload liveness: lost |
| `own_deep_payload_second_unset.c` | uninitialized L30 | the same | payload flag: lost |

[R] f2, C23 and C++20: one error each, at the registered line. gcc and clang, both modes, `-Wall -Wextra -Werror`: clean. `--check-headers` with the drafts installed: 13113 of 13113, 0 orphan goldens. They were run on f2 only, not on Part V's build (v2).

## Raw files, under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/test-mutator-c/`
`base.jsonl`, `peel.jsonl`, `peel.log`, `tool.jsonl`, `tool.log`, `owed.md`, `runs/` (twin outputs), `vpr/`, `aux/` (three programs not proposed), the scripts.
