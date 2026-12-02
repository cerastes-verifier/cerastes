# test-mutator report 1 (Part W; Task 2 written, nothing run)

Nothing was run: not the six tests, not `run_tests.py --check-headers`, not Task 1 (R3). Task 1 waits for the
orchestrator's word that `build/e1e2f-frozen/` exists in lane `work`. I read the plan (head block, sections 3, 4,
6, 8 Part W, 10, 11), record 0064 item 17, `scripts/testdata/lint_step/real_twotypes_e1.vpr` (its `program_start`
and `alloc_struct_0_Q`), `AuditL3TwoTableTests` in `scripts/test_lint_viper.py`, and the precedent tests named below.

## The six files (cap 6; all new; no existing file touched)

Programs: struct Q { int n; int a[2]; } and struct R { int n; int a[3]; } (array member at member index 1, counts
2 and 3), global arrays `static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}}` and `static struct R gr[3]` (zero),
the shape of the auditor's real_twotypes_e1/e2 (Q with 2 cells, R with 5). Both globals are read in code in every
file (no #550). Full initializer list or zero fill, no unused locals, `mode: c23, c++20`.

### Registered `expect:` rows (written before any run; line numbers from `grep -n` on the written files)

| File | Row | One reason | One-edit sibling (proof that the right value verifies) |
|---|---|---|---|
| tests/memory/lint_two_types_main.c | `verified`, `native-ok` | main reads and writes both arrays (constant and variable indexes, a leaf of each, an element-index write through `gr[e]`) | is the control of both twins below; it verifies or the twins prove nothing |
| tests/memory/negative/lint_two_types_main_check.c | `error check @ L30` | the check claims `gr[1].a[2] == 9`; it is 8 after `gr[i].a[j] = gr[1].a[2] + 1` | `== 8` in lint_two_types_main.c (line 30 there is the same check) |
| tests/memory/negative/lint_two_types_main_index.c | `error out-of-bounds @ L32` | `gq[e].n = ...` with e == 2 and gq of two elements; the positive writes `gr[e].n`, gr having three (right for one type, wrong for the other) | `gr[e]` in lint_two_types_main.c |
| tests/memory/lint_two_types_atoms.c | `verified`, `native-ok` | `reads(gq)` and `reads(gr)` in two callees, `owns(gq) && owns(gr)` in a third, a leaf of each read in requires and ensures, `+=` on a leaf of each, all called from main | the control of both twins below |
| tests/memory/negative/lint_two_types_atoms_post.c | `error postcondition @ L41` | `gr[0].n == 0` dropped from bump_both's requires but kept in its ensures: under `owns(gr)` the ensures claim is not implied (line 41 is `}  // <- here`, the closing brace of the void function) | the `&& gr[0].n == 0` in the requires of lint_two_types_atoms.c |
| tests/memory/negative/lint_two_types_atoms_call.c | `error precondition @ L49` | main writes `gq[1].a[0] = 7` before `bump_both();`, whose requires says `== 5` | the program without the write line (lint_two_types_atoms.c) |

Each twin is exactly one edit from its positive (checked with `diff`: main_check 1 value, main_index 1 token, atoms_post 1
requires conjunct, atoms_call 1 added statement; the header lines differ). The twin rule of tests/README.md
(twin line, both modes, `error` twins in an ERROR_TWIN area, every positive named by a twin) is satisfied by
reading; `--check-headers` was not run.

### What is predicted rather than precedented (fail closed either way: a wrong prediction makes a test fail, never verify wrongly)
1. `lint_two_types_main_index.c`: one out-of-bounds row, by the precedent of `array_struct_access_index_high.c` (a
   write through `v[i].x`: nothing else reported). The read-through-an-element precedent
   `array_rows_struct_elem_index_one_wrong.c` got three rows on one line (out-of-bounds twice and permission);
   this is a write to a leaf `n`, not through a member array. If the first run shows more rows on line 32 they are
   registered from that run with the program unchanged (stated in the file's Pre-registered line).
2. Two atoms over two different global arrays in ONE contract (`owns(gq) && owns(gr)`) has no precedent I read. If
   the first run rejects or fails it, the program changes (e.g. split bump_both), not an expectation. I suggest
   edg-backend probes `lint_two_types_atoms.c` end to end before the timed run (method item 4).
3. `lint_two_types_atoms_call.c`: assumes the path ends at the failed call precondition (so the check after it is
   not evaluated). Same for `_post`: main's checks follow the unchanged callee ensures.
4. `native-ok` on both positives: by reading (full braces, no partial lists, all locals used); not compiled.

## Task 1 (Step 0, R3)
Not run. Exact command, when told: in lane `work`, `. build/m4.5e1e2f/box.env &&` then
`python3 scripts/rejections.py build/m4.5e1e2f/s0/rejected-base.txt --bin-dir build/e1e2f-frozen -j <work's count>`
through scripts/box_lane.sh (its syntax is edg-backend's; the file is being edited in the worktree and I have not
read its subcommands). rejections.py runs only `rejected` and `frontend-error` tests, so these six files (all
`verified` or `error`) are not part of it.

## Timed run (when told the joined build is ready and builds are held)
Once, in lane `work`: the six files through `scripts/run_tests.py` (positives first, then twins), time per file
reported, over 60 s reported, stop at over 120 s.

## Questions for the orchestrator
None blocking. (Pointer: the `Pins:` re-pointing task of question 423 was not started.)
