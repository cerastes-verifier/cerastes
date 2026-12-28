# test-mutator, session 1, Part K (briefing 2): report 2

No wrong program verified unplanted. Nothing written into W/tests; no commit; 24 of 24 Silicon runs used; no counsel call. Table: `S/carriers.md`.

## First: limits without a carrier today
1. **A `__wf` framing row whose condition reads no ghost, `_pre` for `_post` in its trigger: no carrier exists.** The row asserts the same proposition (asserting a `forall`
   does not use its trigger), planted once (root draft L259): no change. By reading, today a quantifier ghost's value never enters a framing condition (memory guards beside
   two classes are rejected; one class's framing does not depend on its values), so only a guard's scalar ghost makes a framing row's state observable (carried, below).
   For the orchestrator: the record's sentence "a limit without a carrier blocks the commit" needs this case named (nothing unsound in it). Sessions that lift the
   multi-class memory guard should revisit it.
2. **No existing test carries these; a draft does** (without it Commit 1 is blocked): tie slot -1; tie to another formal's ghost; `__wf` state (obligation and framing);
   binder-free root (the corpus's two binder-free tests have one pointer each). "No existing carrier" is from a text search of `__wf` obligation rows plus the `pure_sum_int`
   run, not from running the corpus. Tie slot +1 has an existing one (`ptr_spec_wf_ties_wrong.c`, L43).

## Should land with Commit 1 (`S/test-mutator/carriers/land/`)
| file | goes to | expect |
|---|---|---|
| `forall_wf_tie.c` | tests/memory/ | verified, native-ok |
| `forall_wf_tie_wrong.c` | tests/memory/negative/ | overflow @ L18 (twin: the file above) |
| `forall_wf_state_wrong.c` | tests/memory/negative/ | overflow @ L25, permission @ L33 |
| `forall_unindexed_root_wrong.c` | tests/memory/negative/ | postcondition @ L24 |
| `forall_unindexed_root_loop_wrong.c` (optional: the loop path of the same limit) | tests/memory/negative/ | invariant-preserved @ L23, NOT RUN in this form |

The twins of the state and root files name existing positives (`ptr_spec_wf_ties.c`, `forall_unindexed_read.c`, `forall_max_index.c`); the harness checks only that the twin exists.
Count pins (`check.sh` floors, `test_run_tests.py`) move with the files: the lander's.

## The guard and consequent limits
All 8 (framing, flag, obligation, clause x `0 == 1`, `0 == 0`) are carried by existing tests; nothing to add. Flag rows turn red by category (`check` for `uninitialized`).

## Other findings
- The lint refuses the unplanted Viper of a loop invariant `b[0] == 100 && cerastes_forall(..)` (rows 179-181, 216-218 of `C/root_base.vpr`): fail-closed, lint-owner's.
- The lint DOES see one fault the briefing lists as unseen: a tie to another formal's ghost that keeps the first formal's slot (refused, L340 of `C/tie_planted.vpr`).
  Ghost and slot both swapped (L368 of the same file) is not refused: that variant is the real limit.

## Ran / did not run
Ran: 24 Silicon runs (3 at once, memrun); emissions with `--cerastes_verify_selftest=silicon_timeout` (no Silicon), c23 and, for the three drafts, c++20; the base lint on
base and planted files; `--check-headers` on the drafts; native `-c` of `forall_wf_tie.c` (gcc, clang, c23, c++20).
Did not run: run_tests.py, the self-tests, viper_mutate.py, anything in c++20 through Silicon. Plants are on c23 text only.
No process of mine is left (other agents' lint and verify runs are live; not mine).
