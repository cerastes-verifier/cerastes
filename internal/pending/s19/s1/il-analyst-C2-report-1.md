# il-analyst-C2, report 1: Part A's code (S19 session 1)

**Outcome: items 1 to 5 are built and the entry programs behave as table T-A said (C23 and C++20). Two things need your decision before Commit 1: four old self-tests now FAIL (their pinned text), and one verdict is lost in a contrived shape.**
Code (uncommitted): `src/vir/lower.cpp` (+292/-9), `src/viper/selftest_cases119.inc` (new, `git add -N`), two lines of `src/viper/selftest.cpp`. `format.sh --check` clean. Shapes: `S/part-a-shapes.md`.

## Needs your word
1. **Self-test: 6228 cases, 4 problems** (base: 0). `mc_lend_owns_cell_ro`, `mc_lend_local_copy_owns_cell_ro` and their `_vacuity` twins (`selftest_cases74.inc`, not mine) pin `(perm(..).lv) - ((..) ? (write / 2) : none))` with outer parentheses. Item 3 makes it a step, `mn__1 := perm(..).lv - (..)`, without them. I would drop the outer parentheses in the two needles (and the title words "the amount stays inline"). It is an expectation change outside the approved flips, so I did not touch it.
2. **A lost verdict** (the plan's stop): `S/c2-p/unseq_keep_rd.c`, two calls unsequenced in one expression (`keep(p) == keep(p)`), the callee keeps a `reads` share, the caller reads `*p` after. Base: verified. New: `permission` at line 8. Cause: the rows of both calls stand before the first call, so item 1 binds the second amount before the first call has taken its share (the base evaluated it at the call). The record's "none of them changes a permission" is false there. Fail closed. The base already refuses the same shape for a range lend (`unseq_keep_range.c`: `lifetime` on both builds), and the sequenced form (`seq_keep_rd.c`) verifies on both. Options: (a) accept and pin it (M8); (b) a site whose full expression already holds a call outside its PRE keeps the base's text (no `amt__`, step or cap), which the lint already accepts, but it narrows item 1's "every cell site". I would take (a). (b) is not written.

## Differences from the record's words (none lends more)
- A guarded atom's step is `g ? step : write` (a loaded pointer may be framed only under `g`). Item 11's list of assignment forms does not say this; lint-owner has it from the shapes file.
- Item 4's terms are those of the calls lowered **before** the lend (lexical order), not "every call of the function". A call reached only by a back edge gets no term: more lent, as today.
- "A local whose one initializer is such a local" is followed one level. An assigned parameter (`p = get()`) is not a "pointer local": no cap.
- No field added to `struct Fn`: the state (`lend_`) stands beside `call_atoms`, inside S19's region.

## What each item changes in the text (for `unname.py`; forms in `part-a-shapes.md`)
1: cell amounts that were inline are `amt__<n> :=`, named in rows and call. 2: minima over two cells or more are `mn__<n>` steps. 3: amount before the cap as a step, then `min(step, amt_j)`. 4: the same with `(none < t__k) ? t__k : write`. 5: liveness sum terms between two different globals are gone. No `t__<n>` is renumbered.

## Evidence
- Entries, lane, binary `il-c2`: `S/lane-runs/il-C2-ta1` (C23), `il-C2-ta2` (C++20), 82 programs each, same outcomes. Every must-verify program exits 0; every wrong twin exits 1 with `permission` (`z_wrong_more_*` print `overflow` for `n + 1` first, then `permission`). `loop_reassign_in` exit 3 (T-A: fails on the base too); `c3_wrong` fails by record 0076 item 14.
- Self-tests: 12 new `lend_*` cases, all pass lowering and Silicon (`run_tests.py`, 12 passed); among them the guard trap (R1) and the cap-after-static-share trap (R2).
- Conditional and sequenced positions (`&&`, `?:`, `if`, loop condition, step, switch): assignments stand inside the branch or loop body; `seq_one.c`, `seq_two.c` verify on base and new (`il-C2-ta5`, `-ta6`). Their union, `seq_calls.c`, does not finish within 500 s on either build.
- Regeneration, `scripts/regen_vpr.py -j 8`: 19,893 of 19,893, rc 0, in `S/c2-regen`. **4,811 files differ from `S/base/vpr`.** By my rough classifier (`S/c2-classify.py`, not `unname.py`: it inlines the new locals and compares without parentheses) **0 differences are outside items 1 to 5**: item 1: 4,097 files; item 2: 378; item 3: 1,523; item 4: 48; item 5: 98 (a file may count in several). The record estimated about 2,600, 120, 1,460, 24 + 38, 115.
- Every guarded term names an output temporary of a call of its method, and every `amt__`/`mn__` is declared and assigned once (`S/c2-checkterms.py`: 138,665 methods, 0 problems).
- `lint_viper.py` (lint-owner's working copy) on 16 new-shape files: clean.

## Not run
Silicon on the capped programs (record, "Existing Viper that changes"): 1,571 `.vpr` of 798 programs, list in `S/c2-capped.txt`. Refusal tags and texts; the lint over the whole regeneration; `run_tests.py` over `tests/`; mutants; `unname.py`. No counsel call.

Untracked at the worktree's top, not made by me: `.codex/`, `AGENTS.md`.
