# test-mutator report 1 (S12 session 1): Part T's tests, "before" outcomes, forecast

## Outcome
31 new test files written in tests/memory/ (15 positives, 16 must-fail twins), flip texts and 5 twins prepared. [R] On the frozen
base every new positive fails with `permission` at its `return`(s) in both modes; [R] on the moved text (S/tools/move_ret.py)
every new test, flip positive and flip twin that has a row to move reports exactly its `expect:` lines. No finding against
the plan's design. No existing test, golden or `expect:` line touched.

## How it was run (all [R])
- Base: `$S/frozen/base/cerastes verify <file> --std=c23|c++20` through memrun, `test-mutator/run_base.sh`, `xargs -P 3`
  (logs `test-mutator/base-log/`, texts `base-vpr/`). Not run through `run_tests.py`.
- Moved: `move_ret.py base-vpr moved-vpr movelist.txt`, then Silicon as the driver runs it (`test-mutator/sil.sh`, exhale mode 2
  with a predicate), errors mapped by the moved `.map` (`judge_moved.py`). The transform ran before `$S/moved/README` existed;
  after it appeared I re-ran it: 0 of 78 texts differ.
- Vacuity (c23, not asked): `assert false` first in every landing of the 15 positives and 3 flip positives: every landing
  (23) reports it (`test-mutator/vac/`).
- Variants of `literal` and `const_array` with the in-loop `return` made a `break`: verified on the base, both modes.
- Native: the positives and flip texts compile with clang 21 and gcc 16, c23 and c++20, `-Wall -Wextra -Werror`.
- `run_tests.py --check-headers`: 11350 of 11350 ok. `test_run_tests.py`: NOT run to completion (my `timeout 590` killed it
  under load; no result).

## Table
Times: base = the whole driver, moved = Silicon alone, each under 3 parallel runs at load ~25; not the plan's §4 comparison.
Back to back, one at a time (c23; array_kept, array_structs, const_array): base text 9.2/9.1/7.8 s, moved 9.4/8.3/6.4 s.

| file | expect (new lowering) | base, both modes | moved text, both modes | base s c23/c++20 | moved s |
|---|---|---|---|---|---|
| `array_structs` | verified | permission@30, permission@43 | verified ok | 4.9/4.8 | 11.8/11.7 |
| `block_param` | verified | permission@19 | verified ok | 3.0/3.0 | 6.0/6.2 |
| `const_array` | verified | permission@22 | verified ok | 6.2/6.2 | 10.3/10.4 |
| `do_once` | verified | permission@20 | verified ok | 3.7/3.8 | 6.3/4.5 |
| `do_while` | verified | permission@19 | verified ok | 3.7/3.7 | 4.4/4.8 |
| `for_switch` | verified | permission@20, permission@22 | verified ok | 3.4/3.5 | 5.2/5.3 |
| `heap_local` | verified | permission@26 | verified ok | 4.1/4.1 | 5.3/6.4 |
| `literal` | verified | permission@20 | verified ok | 4.0/4.0 | 5.0/4.9 |
| `nested` | verified | permission@23 | verified ok | 3.2/3.2 | 3.9/4.0 |
| `owning_local` | verified | permission@26 | verified ok | 3.8/3.9 | 4.8/4.4 |
| `reads_params` | verified | permission@19 | verified ok | 4.8/4.6 | 7.3/6.6 |
| `struct_result` | verified | permission@25 | verified ok | 3.7/3.8 | 6.2/4.9 |
| `struct_value` | verified | permission@24 | verified ok | 3.3/3.3 | 4.4/4.3 |
| `three` | verified | permission@19, permission@22, permission@31 | verified ok | 3.4/3.3 | 4.3/5.2 |
| `void` | verified | permission@19 | verified ok | 3.2/3.2 | 4.3/4.7 |
| `negative/array_kept` | lifetime@34 | lifetime@34, permission@47 | lifetime@34 ok | 5.0/4.1 | 12.9/14.6 |
| `negative/const_array_post` | postcondition@22 | permission@22 | postcondition@22 ok | 4.6/4.7 | 10.0/10.8 |
| `negative/do_once_post` | postcondition@20 | permission@20 | postcondition@20 ok | 3.0/3.2 | 5.5/6.4 |
| `negative/do_while_post` | postcondition@19 | permission@19 | postcondition@19 ok | 2.9/3.2 | 4.7/4.5 |
| `negative/freed_before` | permission@19 | permission@19 | permission@19 ok | 3.2/3.1 | 4.7/5.0 |
| `negative/heap_leak` | leak@31 | permission@25 | leak@31 ok | 3.5/3.6 | 7.0/6.4 |
| `negative/literal_post` | postcondition@20 | permission@20 | postcondition@20 ok | 3.6/3.5 | 4.8/4.9 |
| `negative/nested_leak` | leak@35 | permission@27 | leak@35 ok | 3.3/3.4 | 5.5/5.1 |
| `negative/owning_leak` | leak@25 | leak@25 | leak@25 ok | 3.5/3.6 | 4.8/5.4 |
| `negative/reads_value` | postcondition@19 | permission@19 | postcondition@19 ok | 4.6/4.2 | 10.3/7.9 |
| `negative/struct_result_wrong` | postcondition@26 | permission@26 | postcondition@26 ok | 3.5/3.6 | 5.6/5.8 |
| `negative/switch_post` | postcondition@22 | permission@20, permission@22 | postcondition@22 ok | 2.8/2.9 | 5.4/5.2 |
| `negative/three_second` | postcondition@22 | permission@19, permission@22, permission@31 | postcondition@22 ok | 3.0/3.0 | 4.3/4.2 |
| `negative/value_changed` | postcondition@25 | permission@25 | postcondition@25 ok | 3.0/3.0 | 5.3/5.3 |
| `negative/void_noreturn` | noreturn@17 | noreturn@17 | noreturn@17 ok | 2.5/2.6 | 3.8/3.7 |
| `negative/void_post` | postcondition@19 | permission@19 | postcondition@19 ok | 2.8/2.9 | 4.2/4.0 |
| `flips/loop_reassigned_param_return_no_atom` | verified | not run | verified ok | - | 6.6/4.7 |
| `flips/own_list_loop_return_frame` | verified | not run | verified ok | - | 10.8/11.3 |
| `flips/own_list_loop_return_in_ordinary` | verified | not run | verified ok | - | 8.0/8.1 |
| `flips/loop_reassigned_param_return_consumed` | permission@23 | permission@23 | permission@23 ok | 3.9/4.3 | 5.5/5.3 |
| `flips/loop_reassigned_param_return_no_atom_value` | postcondition@19 | permission@19 | postcondition@19 ok | 4.8/4.8 | 6.5/6.6 |
| `flips/own_list_loop_return_frame_mended_last_leak` | leak@34 | leak@34 | no row moves | 9.0/8.6 | - |
| `flips/own_list_loop_return_frame_rest_leak` | leak@34 | permission@30 | leak@34 ok | 8.2/7.3 | 11.2/11.3 |
| `flips/own_list_loop_return_in_ordinary_post` | postcondition@29 | permission@29 | postcondition@29 ok | 5.2/5.0 | 9.0/8.7 |
| `noret_literal` (positive with the in-loop `return` made a `break`) | verified | verified, verified | - | 5.0/4.9 | - |
| `noret_const_array` (positive with the in-loop `return` made a `break`) | verified | verified, verified | - | 6.3/6.2 | - |

## Notes on shapes
- `literal`: the frame item beside the held literal is a parameter the function assigns (`int *t = p; p = t;`), not a block
  site: a block site beside a literal pointer local in a loop fails "on entry" on the base (m4.8.md; spikes l1, l5). So no new
  test has a literal holder AND a block site.
- `const_array`: a `const` global (read-only holder) and a local `const` array, beside a block site.
- `array_structs`/`array_kept`: after the first base run I changed `a[0].x + a[1].y != 0` to `a[0].x != 0` (the twin's loop
  writes `a[1].y`, so the sum gave a second, unrelated `overflow` on my own program); both rerun.
- `void_noreturn` is NOT in the plan's list: a reachable `return;` in a loop of a `[[noreturn]]` function, `noreturn` at the
  return (same on the base). No existing test has a `noreturn` row in a landing (the sweep's list names no such source), and
  7a moves that row. Drop it if unwanted.
- `freed_before` ends with `abort()` after the loop so that only the in-loop `return` fails (the spike's w1 failed twice).
- `owning_leak`, `freed_before`, `void_noreturn` already report their line on the base; they are the guard that the row does
  not get lost in the move.
- 31 files against the plan's "about 28".

## For Commit 1: the flips (nothing moved yet)
Texts under `$S/test-mutator/flips/tests/memory/`:
- F1 `own_list_loop_return_in_ordinary.c`, F2 `own_list_loop_return_frame.c`, F3 `loop_reassigned_param_return_no_atom.c`:
  `git mv` the file out of `negative/`, then overwrite it with the text.
- Twins to copy into `tests/memory/negative/`: F1 `own_list_loop_return_in_ordinary_post.c` (postcondition@29);
  F2 `own_list_loop_return_frame_rest_leak.c` (leak@34); F3 `loop_reassigned_param_return_no_atom_value.c` (postcondition@19);
  mended F2 `own_list_loop_return_frame_mended_last_leak.c` (leak@34); mended F3
  `loop_reassigned_param_return_consumed.c` (permission@23).
- The two mended twins hold on the base today (they could land in any commit).
- `--check-headers` on the tree with the flips applied: not run.
- F1's twin positive `own_list_loop_return_after_ordinary.c` keeps its two `_post_` twins.

## Open points (for the orchestrator)
1. Two existing positives' `// Pins:` comments go stale with the flips (they name the limit files / the limit):
   `own_list_loop_return_frame_mended.c` line 4 and `own_list_loop_return_after_ordinary.c` line 4. Comment-only edits of
   existing tests; I would make them in Commit 1, no `expect:` line touched. Not done: needs your word.
2. edg-backend's `moved/README` says the 14 void landings of V-1 are empty and "the cut for a void return leaves calls in the
   loop". My three void tests' landings are NOT empty (block rows / `assert false`). Nothing for me to do; for whoever reads V-1.
3. Not done, not asked here: the count pins of `test_run_tests.py`, the mutation lane, the probe of the Memory page's two
   fragments (the orchestrator's state log mentions it: on the new binary).

## Processes
None left running (my batches all returned; `test_run_tests.py` was ended by its own `timeout`).
