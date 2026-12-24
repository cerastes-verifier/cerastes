# test-mutator report 2 (S12 session 1): flips applied, Silicon set, new tests on new1, Memory page probes

## Outcome
No stop. All 113 V-1 pairs report on both binaries exactly their `expect:` lines; the 84 runs of the new and flipped tests
pass on new1 with no correction. **The Memory page's sentence is wrong in one of its two examples** (below).

## 1. Flips (working tree only, plain mv/cp; nothing staged) [R]
- F1 to F3 moved out of `tests/memory/negative/` with the prepared texts; five twins copied into `negative/`.
- Comments only, line counts unchanged: `own_list_loop_return_frame_mended.c` line 4, `own_list_loop_return_after_ordinary.c`
  lines 4 and 5, `loop_reassigned_param_return.c` line 4. No `expect:` line of a kept test touched.
- `run_tests.py --check-headers`: 11355 of 11355 ok.

## 2. The Silicon set [R] (`test-mutator/silset.tsv`, `pair_run.py`, raw `silset/*.json`)
- 113 program-mode pairs, base then new back to back, `-P 3`, the driver's whole run through memrun; every error line compared.
- Base sources: `S/base-wt` (old `expect:` lines); new sources: `$W` (F1 to F3 under their new names).
- 0 misses on either side. 107 pairs give the same outcome; 6 differ = the three flips in both modes (permission -> verified).
  On new1: 58 verified, 55 with errors.
- Time (§4, new <= 1.5 x base + 10 s): 0 programs over. Totals base 1019 s, new 1014 s; median 8.9 / 8.7; max 16.7 / 16.7.
  Largest difference: `owning_field_loop_local_written.c` c23, 13.0 -> 16.7. Load was 12 to 60 during the run (others').

## 3. New and flipped tests on new1 [R]
- `run_tests.py -j 3` from a side tree (copy of scripts, include, tests, doc; its own `build/env.sh` naming
  `frozen/new1`; `$W/build` not touched; removed afterwards): 42 files (31 new, 3 flipped, 5 twins, 3 kept positives),
  `172 passed, 0 failed, 0 skipped`, native-ok clang 42 and GCC 42 runs. Log `test-mutator/step3.log`.
- Driver times (84 runs, load ~50): 2.8 to 10.2 s, total 462 s (`test-mutator/step3-times.tsv`).
- No correction under question 160.

## 4. Memory page probes [R] (`test-mutator/page/*.c`, logs beside them)
The bullet: "a `return` inside a loop whose own expression reads something the loop does not carry (`return s->count;` in a
loop over the list of `s`, or `return *p;` in a loop of a function that assigns `p`): `permission` at the read ..."

| probe | base | new1 |
|---|---|---|
| `assigned_read` (`return *p;`, `p` assigned) | permission at the return | permission at the return (c23, c++20) |
| `assigned_local` (read into `v` before the loop) | permission ("returns without owning `*p`") | verified |
| `assigned_atom` (`cerastes_owns(*p)` written in the invariant) | not run | verified |
| `list_read` (`return s->count;` in the list loop) | **rejected** `unsupported_statement` at the loop | **the same** |
| `list_local` (`int c = s->count;` before the loop) | permission | verified |
| `list_loop_plain_return` (`return 0;` in the list loop) | permission | verified |
| `holder_ordinary_read` (ordinary loop, `return s->count;`, `s` a list holder) | permission | verified |
| `struct_block_read`, `int_block_read` (ordinary loop, read of a `requires` block only in the return) | verified | verified |

- **`return s->count;` in a loop over the list of `s` does not report `permission`: it is rejected** ("a loop whose
  invariant holds an instance of a predicate ... and uses the pointer variable "s", which is not the argument of an instance
  of its invariants (record 0070 item 11: M8)"). That limit is older than S12 and holds for any use of `s` in such a loop.
  The same words stand in the plan's §1 "Not built" and answer 1111 (`permission` at the read in a predicate loop): as far as
  I probed, that case does not occur (a predicate loop refuses the pointer before any row). I did not search for another
  predicate-loop shape that reaches `permission`.
- `return *p;` behaves as the page says. In an ordinary loop, a read of a `requires` block or of a list holder's header in
  the return verifies, so no ordinary-loop example other than the assigned parameter came up.
- Proposed text (mine, for whoever holds the page):
  "* a `return` inside a loop that reads, in its own expression, through a parameter the function assigns (`+return *p;+`
  where the function assigns `p`): `permission` at the read, as for any access inside the loop; read it into a local before
  the loop and return the local, or write `+cerastes_owns(*p)+` in the invariant. What the function's `ensures` hands back
  at that `return` needs nothing in the loop."

## 5. Not done
- The count pins of `scripts/test_run_tests.py`: waiting for the il-analyst's number.
- `test_run_tests.py`: see the hand-back.
- The mutation lane; `--check-doc-examples` / `build_docs.sh`.

## Processes
My batches all returned. The side tree is removed.
