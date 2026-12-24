# edg-backend-c report 1 (M4.7 s7, Part B2, the encoder; question 830 applied)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Claims are [R] unless marked [I].

**Outcome: the B2 reader is built in `$S/b-dev`; with il-analyst-c's VIR and lowering the frame case and the two-place case verify. On the final stack the corpus Viper is byte-identical to the base and the only changed verdicts are the four approved flips (three of item 23, one of question 830).** No decision is needed.

## Patches
- `$S/part-b2-encoder.patch` (`src/backend/encode.cpp`, `internal/encoding.md`): on top of `refs/tmp/m4.7-s7-b1c` with `part-b1-doc.patch`; applied to that base it gives b-dev's two files byte for byte.
- `$S/part-b1-doc.patch` (`internal/encoding.md` only, against `b1c`): the getter over `x` in a `check` is now accepted, and the B1 section has the loop's rows.
- Question 830's `part-b1check-encoder.patch` is in b-dev (merged by `git merge-file` with `b1c`; same hunks, no conflict). `part-b1check-encoder.patch` itself is what `refs/tmp/m4.7-s7-b1c` already holds.

## What the reader does (`encode.cpp`)
- `loop_instance`: `P(*n)` (the IL node `eok_indirect` over the parameter's `enk_variable`, `body_place_var`) after an unguarded `cerastes_owns(*n)` in the loop's invariants is `loop_place_instance`: once per place, argument the body's read `Deref(Local n)`. Which function may hold such a loop is the loop's rules'.
- `predicate_loop_ok`: `owns(*n)` is the one admitted atom, only beside the loop's instance over `*n`; `n` is then no holder. `requires_atoms_stay_in_frame` lets the pair `owns(*n)`/`P(*n)` of the `requires` stand.
- `application`: `g(*n)` after the loop's own instance; `cerastes_old_value(g(*n))` there with the contract's argument `Deref(Formal k)`; as a loop measure refused with its own text; in a `check` and ghost code as before.
- Every other refusal is `vir::predicate_loop_by_ref`'s, reported at the loop keyword.

## New texts a user can meet (for the pages)
- `unsupported_annotation` at the instance: `... in a loop invariant over the place `*n` without an unguarded `cerastes_owns(*n)` earlier in the invariants of this loop: write `cerastes_owns(*n) && P(*n)` (record 0076 item 23)`.
- `unsupported_annotation` at the measure's argument: `... in a loop `decreases` that is the place `*n` (...: M8, record 0076 item 23)`.
- `unsupported_statement` at the loop: the helper's phrases.

## B1's text and older lines
No line that B1 added is changed (checked against `part-b1-encoder.patch`). B2 adds beside them, and changes these older lines: the conjunct walk of a loop invariant, the getter's `old_value` and `in_loop` branches and the later "neither Formal nor Result" test, `invariant_holds_instance` (a defaulted parameter for a place), `predicate_loop_ok`'s atom and holder tests, `requires_atoms_stay_in_frame`.

A refusal that changes its category, by construction: a loop with `owns(*n) && P(*n)` in a function whose `requires` holds no pair was `unsupported_annotation` at the instance and is now `unsupported_statement` at the loop (record 0076 item 23: "refuses the loop"). No existing test has the form (the texts below).

## Proof
Final stack: b-dev with il-analyst-c's last edit (`vir.cpp` 10:06 local, his goto fix included), the 830 change and B2; `$S/edg-backend-c/proof-final/` (`steps.txt`, `cmp.txt`, `rejections.txt`, `rej-out/`), run inside `MEM_ONE=34G memrun`, 8 jobs.
- Regeneration against `$S/base/vpr`: 31070 files in both, only `.regen.lock` and `MANIFEST` differ.
- `rejections.py`: the only changes, C23 and C++20 both, are `pred_addr_reject_loop.c`, `pred_addr_reject_loop_beside.c`, `pred_place_reject_predicate_loop.c` (B1, B2) and `pred_addr_reject_getter_check.c` (830), each to `<verified>`. It exits 1 for these header mismatches.
- `rejtexts.py`: 5880 texts; apart from the paths of the binary and the wrapper, only those four files' eight texts differ. So the pins that must not move did not.

## Drafts (`$S/test-mutator/B2`, `B1check`; C23 and C++20; `$S/edg-backend-c/final/`)
- **B1check:** all three as predicted (6 runs).
- **B2 verified and must-fail, Silicon, 2 at a time:** all eight positives verify; `two_places` verifies since il-analyst-c's `old_value` fix.
- **Six drafts' predictions are wrong** (the test-mutator's file; the program is right to report what it does):

| Draft (`negative/pred_place_loop_`) | Predicted | Found | Correction |
|---|---|---|---|
| `fill_count_after` | postcondition 77 | and check 85 (`main`'s check of the wrong count) | list both, or drop `main`'s check |
| `fill_dropped` | leak 79 | and check 88 | the same |
| `two_places_other_count` | postcondition 78 | and overflow 68 (the count in the `ensures` is unbounded) | bound the count |
| `pop_kept_cell` | permission 80 twice | permission 80 once (the framing row) | list it once |
| `pop_no_store` | permission 71 | permission 78 (a held row of the back edge stands at the closing brace) | line 78 |
| `pop_store_unowned` | two permission at 79 | `unsupported_statement` at the loop: `q` is a pointer the loop uses and no holder | store without a second pointer variable |

- **The 15 `reject_` drafts** (no Silicon): as predicted, but two:
  - `reject_do_while` predicts `call_in_annotation`; it is `unsupported_statement` at the `do` line (the loop is refused whole, as for B1). In C++20 the line is the invariant's, because of the `// <- here` comment on it (older, fails closed): no comment on that line.
  - `reject_assigns_n` passes for the wrong reason: `n = m` uses `m`, which the older holder rule refuses first. With `n = NULL;` it reaches item 23's refusal (`$S/edg-backend-c/probes/p13_assigns_null.c`, L72).

## Found on the way
- A gap in the helper (an instance over `*b` with no pair passed it): told il-analyst-c, closed.
- A lowering defect (`old_value(g(*n))` with two places put a framing row for the framed `*b`): told il-analyst-c, fixed.
- **The stray `.vpr` in the worktree root was mine** (a `--keep-vpr` without a path), not il-analyst-c's.

## Not done
No `run_tests.py` run. No test file written or changed. `format.sh` not run whole (the pinned clang-format on `encode.cpp` only).

## Processes
None left. My 2.7 GB of regenerated `.vpr` trees, objects and binary copies are deleted; 70 MB of outputs and scripts stay in `$S/edg-backend-c/`. I am past 300k tokens: use a fresh agent for more work (state: `$S/edg-backend-c-state.md`).
