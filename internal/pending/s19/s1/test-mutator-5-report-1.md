# test-mutator-5, report 1 (S19 session 1)

**Outcome: points 1 and 2 are in the tree and pass in both modes on `a2`; the drafts for question 2236 are outside the tree. `--check-headers` 16628 of 16628 ok, 0 orphan goldens. native-ok (clang, GCC) passed on every test that has the line. No counsel call. Nothing committed or staged.**

## In the tree (seconds: c23 / c++20, this workstation, frozen `a2`, shared load)
| file (under tests/) | expected | outcome | s |
|---|---|---|---|
| memory/call_lend_local_range_cell_literal.c (new) | verified, native-ok | PASS | 3.3 / 3.2 |
| memory/call_two_given_results_literal.c (new) | verified, native-ok | PASS | 2.9 / 2.9 |
| memory/negative/call_lend_local_range_cell_literal_kept.c (new) | permission @ L21 | PASS | 3.0 / 2.9 |
| memory/negative/call_result_reads_kept_held.c (new) | permission @ L34 twice | PASS | 2.4 / 2.5 |
| memory/negative/call_two_given_results_literal_destroyed_twice.c (new) | permission @ L39 | PASS | 3.0 / 2.9 |
| memory/negative/static_local_ext_block_borrowed_content.c (smaller) | check @ L41 (unchanged) | PASS | 4.3 / 4.1 |
| memory/static_local_ext_block_borrowed.c (twin, untouched) | verified, native-ok | PASS | 5.5 / 5.4 |
| long/memory/negative/static_local_ext_block_borrowed_content_result_held.c (new, timeout 900) | check @ L41 | PASS (`--long`) | 201.5 / 13.7 |

The five new ones carry the record's text: the emitted Viper has item 3's `amt_0` cap (literal cell tests) and item 4's guarded `o` cap (two-results tests). `call_result_reads_kept_held.c`'s twin is the two-results program, not its own right form (il-analyst-C5: that form is exit 3 on the base and on `c5`).

## The slow test (question 2237)
- What made it slow: `from_parameter` holding the result of `where()` (`int* q = where();`) across `refill(o)`, in C23. C23 differs from C++20 in the Viper only by the int-coded conditions `((x == null ? 1 : 0) != 0)`.
- `from_parameter` alone is NOT enough: over 190 s here, 351 s on the lane. Dropping the uses of `q` after the check does not help (336 s); using `q` before the branch does not (319 s). Without the call of `where()`: 15 / 13 s on the lane, 4 s here (lane run `tm5-v1`).
- The small test is the old one without that call and the two lines that use `q` (a comment stands in the call's line, so L41 holds); `from_global` and `from_malloc` stay. Same outcome on the base. The pin is kept: `where` still hands out the `static` local, `refill`'s contract and the call's rows still hold it, and the cap at `refill(o)` is still emitted. What the default tier loses: a caller that also holds the handed-out pointer across the call (in the long test).

## Question 2236: drafts in S/tests-a6/memory/ (seconds c23 / c++20)
| draft | expected | a2 | base (c23) | s |
|---|---|---|---|---|
| call_keeps_owned_result_lent.c (was ..._pin) | verified, native-ok | PASS | permission | 3.3 / 3.3 |
| const_stat_struct_lend_live_keeper.c (was ..._keep) | verified, native-ok | PASS | permission | 2.8 / 2.8 |
| negative/call_keeps_owned_result_lent_back.c (k24) | permission @ L24 | PASS | permission | 3.1 / 2.9 |
| negative/call_keeps_owned_result_member.c (k09) | permission @ L23 | PASS | permission | under 3 |
| negative/const_stat_struct_lend_live_keeper_group.c (h20) | permission @ L27 | PASS | permission | 2.6 / 2.7 |
| negative/call_keeps_owned_result_third.c (k19: the error is false) | permission @ L24 | PASS | permission | under 3 |

- "keep" in this family names must-fail files, so the verified one is `_keeper`; "pin" is wrong once verified.
- The first draft adds `(void)p;` to the old program (native-ok would fail on the unused parameter). The second's header is rewritten: the old one was wrong (auditor A2).
- Both `_member` and `_lent_back` are needed: `memory/call_keeps_owned_result.c` loses its only must-fail twin with the old pin; `_member` names it.
- A copy of `tests/` with the moves below applied passes `--check-headers`: 16632 of 16632.

### Commands (only on the owner's word; at the commit, not before)
    W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19; A=$W/build/s19/s1/tests-a6/memory; N=tests/memory/negative
    git -C $W mv $N/call_keeps_owned_result_pin.c tests/memory/call_keeps_owned_result_lent.c
    git -C $W mv $N/const_stat_struct_lend_live_keep.c tests/memory/const_stat_struct_lend_live_keeper.c
    cp $A/call_keeps_owned_result_lent.c $A/const_stat_struct_lend_live_keeper.c $W/tests/memory/
    cp $A/negative/*.c $W/$N/
    git -C $W add tests/memory/call_keeps_owned_result_lent.c tests/memory/const_stat_struct_lend_live_keeper.c \
      $N/call_keeps_owned_result_{lent_back,member,third}.c $N/const_stat_struct_lend_live_keeper_group.c

### Files that name the old tests (none in `tests/`, `scripts/`, `tests/README.md`)
| file | edit |
|---|---|
| internal/notes/m8.md l. 1177 (Question 394) | "Mended in part by record 0086 item 3. Still a false `permission`: a third keeping call (pinned, `negative/call_keeps_owned_result_third.c`); two places of one parameter by the order of its atoms (auditor A2 k13, k22; not pinned)." Name `call_keeps_owned_result_lent.c` as the verified form. The `keep_slot` form in the same entry now verifies (below). |
| internal/decisions/0081 l. 247 | add "(amended by 0086 item 3: mended in part; the pin is now `call_keeps_owned_result_lent.c`, what is left is pinned by `call_keeps_owned_result_third.c`)" |
| doc/modules/ROOT/pages/memory.adoc ~l. 2683 | replace the paragraph: "A call that keeps what it is lent takes only from the caller's own share of that object. A known limit: from the third such call over one object, and for some calls where one parameter holds two places, the caller can still be refused with xref:error-messages.adoc#_permission[`permission`] where it returns, although it never lent what the message names." |
| internal/questions.md 2236 | the owner's answer |
| internal/decisions, 0086 | wherever it says 394 is mended: "in part" |
| internal/pending/s15/s2/rows.md l. 43, 55; .claude/plans/m4-5e1f-range-call-rows.md l. 140; reports under internal/pending/ | history: no edit. The mutant of rows.md l. 55 is still killed by `const_stat_struct_lend_loaded_keep.c` (auditor A2 note 1); `_keeper_group.c` does not kill it |

## Also seen
- The unpinned form of 394 in `m8.md` (`requires(owns(*d) && owns(*s)) ensures(owns(*d)) { keep_slot(s); }`): base `permission`, `a2` verified, both modes (probe `S/test-mutator-5/keep_slot.c`). Right program. No test added.

## Not run
Mutation runs over the new tests (`viper_mutate.py`); the lane for points 1 and 3; `tests/` as a whole.
