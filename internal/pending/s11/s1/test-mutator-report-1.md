# test-mutator report 1 (S11 session 1, phase 1)

## Outcome
Part A's tests are written and pre-registered, their "before" column is measured, and `unit_switch.py` is built and tried
on 11 programs. No `expect:` line was changed after a run. One decision for you: the plan's "remove `native-ok`" cannot
work (below). `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11`, `S` = `W/build/s11/s1`.

## Part A tests [R]
- 24 new files in `W/tests/memory/` and `W/tests/memory/negative/` (`heap_array_loop_cell_*.c`, `heap_char_loop_cell_*.c`;
  10 positives, 14 twins), all `c23, c++20`, positives `native-ok`.
- 3 F1 files in `S/test-mutator/f1/` (the positive `heap_array_loop_struct_member_ptr_unit.c`, program identical to the old pin but
  for the `// <- here` comment; twins `negative/..._false_check.c`, `..._old_value.c`). Not moved, old pin not removed: resume me for the proofs.
- Table: `S/test-mutator/prereg.md` (expectation, row, before, oracle per file). `python3 scripts/run_tests.py --check-headers`:
  10961 of 10961 ok.

**Before (frozen base, both modes, `--jobs 1`; `before-pos.log`, `before-neg.log`)**
- The class fails with `permission` in the loop: all 10 class positives (F1 included). `interior` verifies, as predicted (range place).
- **No evidence for the row** (they pass on the base): `freed_before` (`permission @ L30`; it guards against the cell place granting
  an amount not held), `interior_wrong` (with `interior`).
- The other 14 twins (F1's two included) report only the class's `permission` on the base, never their own row (`callee_twice`: wrong
  line, L25 for L30; `never_freed`: no `leak` shown).

**Oracle probe (an extra run, not in plan §7; `oracle.log`, `oracle.py`)**: since the base shows almost no twin's own row, I ran each
program with the unrelated array taken away (line numbers kept; `array_and_member`'s `p` made `long`), c23 only. All 23 probes
report exactly their `expect:` line: every positive verifies, every twin fails at its one row. The one failure is native-ok of my probe
copy of `callee` (my edit left `g`'s `n` unused). Not probed: `either`, `either_old`, `interior`, `interior_wrong` (the array is inherent).

## Part U tool: `S/tools/unit_switch.py`
Subcommands `select`, `apply`, `check` (no Silicon), `triage`; usage in the file's header. Not run on the corpus.
- `select` on the finished base regeneration (12,696 files): **681** programs, the plan's number [R].
- Trial on 11 programs (`S/test-mutator/u-scratch/`: C, C++, doc example, long test, char, false-alarm pins): `check` 0 problems; the
  appended lines build with gcc and clang under `-Wall -Wextra -Werror` in c23 and c++20 (2 files tried) [R].
- A program that refuses the appended lines is restored byte for byte and listed `skipped` (tried with `#define free(x) ]`).
- The switch check reports a missing function, and a missing value field (tried both). `triage` tried on fabricated logs only.
- It edits only a detached checkout or a `u-scratch` tree, never `W` or the main checkout.
- **Method names are compared without the `__<n>` index, counted**: the index renumbers when the appended function adds
  `malloc`/`free` instances, so the plan's "keep their names" cannot be literal (11 of 11 "problems" on the first try) [R].

## Decision needed
**`native-ok` is kept, not removed.** `run_tests.py`'s `policy_problem` (called from `read_header`) makes a positive test that includes
`<cerastes.h>` without `expect: native-ok` a bad header, so removing it, or replacing the line with a comment, would fail nearly every
positive of Part U before it runs. The appended function is plain C23/C++20 with no annotation and builds natively, so keeping the line
changes no outcome and moves no line. I would accept this and file it as a deviation.

## Deviations
- The above; the oracle probe (23 extra Silicon runs).
- Runs here: three batches of 22, 32 and 23 runs, one at a time at `--jobs 1`. Together they pass 40; each batch is under it.
- `unit_switch.py`'s appended block also carries a marker comment (`// S11 Part U: ...`), no header key.

## State
No process of mine is running (the java/test processes left on the machine are M4.6's and edg-backend's; untouched).
State: `S/test-mutator-state.md`.
