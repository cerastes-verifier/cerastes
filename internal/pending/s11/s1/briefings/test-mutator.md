# test-mutator (S11 session 1), phase 1: Part A's tests, pre-registered; Part U's tool

Read first: `$S/briefings/common.md`. Role `test-mutator`: report `$S/test-mutator-report-<k>.md`, state
`$S/test-mutator-state.md`, scratch `$S/test-mutator/`. **Machine share: 1 verifier run; you are the session's one
`run_tests.py` runner.** You own `tests/`, the doc examples, the harness, `$S/tools/unit_switch.py`. (The il-analyst owns
the self-test cases; the lint-owner the lint and its tests.)

**Read:** plan §1 (the form table, F1), §2 (19a), §3 "Part A" (your bullet) and "Part U"; `tests/README.md`;
`internal/pending/s11/planning/spikes.md` and the programs of `spike1/`; `tests/memory/heap_array_loop_*.c`,
`heap_char_loop_*.c`, `heap_loop_member_param.c` and their `negative/` twins for the house style.

**A. Part A's tests** (about 26 files, `tests/memory/heap_array_loop_cell_*.c` and `heap_char_loop_cell_*.c`, twins under
`tests/memory/negative/`; both modes; each positive with `expect: native-ok`), as the plan's bullet lists them:
- **F1:** `tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c` becomes the positive
  `tests/memory/heap_array_loop_struct_member_ptr_unit.c` (`expect: verified`, `expect: native-ok`; its "Pins:" text
  rewritten to say S11 gave the pointer its place; the program text unchanged but for the `// <- here` comment). Write the
  new file and `rm` the old one in the working tree **only when the orchestrator resumes you for the proofs**; until then
  keep the new one under `$S/test-mutator/f1/`. This is the one pre-approved flip.
- **Positives** of spike 1's class: a member of a parameter's block, a nested member, an element of an array member, a
  callee's cell (`ensures(r, cerastes_owns(*r))`), a `char` member beside a character buffer; the array and the member
  pointer in one loop; the pointer that is either at run time; a user invariant that reads `*r`; a cell the loop does not
  write whose value is checked after it; an interior pointer of a held array (`r = &p[1]`: the range place carries it).
- **Twins, each failing at its own row for one cause:** a false check after the loop of **each** shape; a check of the
  old value after a loop that wrote the cell; the structure freed before the loop; the structure never freed (`leak`); the
  array's store one past its end; the callee's cell given back twice.
Pre-register every `expect:` line **before any run** (`$S/test-mutator/prereg.md`: file, expectation, the row you expect
to fail and why). Then run each new file once on the frozen base (`$S/frozen/base/README` is the ready signal; the wrapper
`$S/tools/wrap_run_tests.py`; in both modes, `--jobs 1`), with the outcome beside each in a "before" column: the class must
fail with `permission` on the base, and what does not is listed (it is then no evidence for the row). Do not correct a
positive's `expect:` line from the base's result.

**B. Part U's tool** `$S/tools/unit_switch.py` (it runs after Commit 1, in a detached checkout that is never committed;
plan §3 "Part U" is its specification: read it word by word):
- input: a checkout's root, the base regeneration directory (`$S/base/vpr`) for the selection (every program whose base
  Viper declares `field tok` and has a `while`: 681 expected), an output manifest;
- it appends, in place, after the last line, `#include <stddef.h>`, `#include <stdlib.h>` and one function (a name no test
  uses: check with grep) that allocates and frees an array of each of the eight integer types and a buffer of each
  character type, in the C23 or C++20 spelling the file's modes need; removes the copy's `native-ok` line only by
  replacing it so that **no line number moves** (say how); changes nothing else;
- a program whose language, headers or options refuse the appended lines is listed and skipped (never silently);
- a self-check mode over the frozen base without Silicon (`--cerastes_verify_selftest=silicon_timeout`): the appended
  program still lowers, its Viper has the array switch on (an array-allocated type's whole-block rows) and the functions of
  the original keep their names.
- a triage report skeleton: per program, expected against actual, sorted into the plan's three classes.
Test the tool on about 10 programs in `$S/test-mutator/u-scratch/` (no Silicon). It is not run on the corpus until the
orchestrator says so.

Hand back when A's "before" column and B are done (report 1). If the base binary is late, do B first.
