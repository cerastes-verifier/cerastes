# test-mutator report 13 (Tasks 13 and 14), M4.5e2 session 1, 2026-12-02

## Task 13: Part B's run and Flips P's sample (lane edg, refs/tmp/e2-jb1 f91ade1045, 4 jobs, builds held; lane `git status --short` empty)

### (1) ptr_step_owning_member.c: `#include <stddef.h>` added on the old blank line 7: no line moved (rows unchanged by the include).

### (2) Part B's run (once): the 24 current ptr_step_* files, 20:23 UTC, output build/m4.5e2/t13/out.txt
**79 passed, 4 failed (2 files, both modes); native-ok clang 16, GCC 16; wall 99.7 s. No exit 3.** Times: ptr_step_bounds 23.9 s, global 21.5, element 21.0, member 20.5, loop 20.4, loop_wrong 20.3, cell 20.3 ... every other verifying file 10 to 19 s; the four rejection files 0.0 to 0.1 s. None over 60 s.
Failures, both question-160 corrections of NEW files (neither an existing test):
1. negative/ptr_step_owning_loop.c: expected `leak @ L21`; got `leak @ L21` AND `null-dereference @ L21` ("adds to `p`, which may be null": p++ in the loop adds to p, which the invariant does not say is non-null). The designed row is there; the neighbouring row at the same line is registered beside it (`// expect: error null-dereference @ L21`); the header grew one line, so the blank line 9 was removed and p++ stays at L21; Pins says so.
2. negative/ptr_step_owning_member.c: expected `leak @ L18`; got **`permission @ L17`**: "owning field `p->q` receives a pointer that is not the start of a block the function holds", and NO leak row. Category changed (leak to permission), not just a line. **Flag for you**: the designed reason (the step loses the block held by an owning member) is reported, at the update, by the store rule of owning fields; I took it as the correct row and registered `error permission @ L17` (marker moved to L17; Pins records the first run). If the record means p->q++ to be a leak, say so; as it is, the function is rejected either way (fail closed).
Rerun of those two files once (lane edg, build/e2-t13b): **4 passed, 0 failed** (14.7 s, 13.9 s).

### (3) Flips B: `tests/memory/negative/reject_ptr_step_incdec.c` and `reject_ptr_step_compound.c` deleted in the worktree (tracked files, `rm`, not staged; no other file mentions them). `--check-headers tests/memory`: 3409 of 3409 headers ok, 0 orphan golden files (taken after Task 14's files were added).

### (4) Flips P's sample (once, same build): 200 files, list build/m4.5e2/t13/sample-200.txt
Chosen from build/m4.5e2/fp1-changed-tests.txt (1336, of which 7 are tests/long and not used) by an even stride over the sorted rest: 175 test files (6 of them tests/vlibc, the rest tests/memory, positives, negatives and .cpp) and 25 doc examples evenly spread over fp1-changed-docs.txt (134). Run 20:26 UTC, in the lane's own tree (every path existed), output build/m4.5e2/t13/out-sample.txt.
**784 passed, 0 failed, 0 skipped; native-ok clang 195, GCC 195; "390 files expected" for the Viper cross-check; wall 1144 s (19 min) at 4 jobs; rc 0. Every outcome is PASS. No exit 3.**
Times over 60 s (4 jobs, one file's wall time, six running beside each other): written_atom_member_gives_away.c **162.0 s** and doc/.../memory/owning_field_loop_alias.c **142.8 s** (both over your 120 s stop line; the run was not stopped because it was a single batch and had ended before I could act; they are known heavy loops), owning_field_loop_pointer_arg.c 101.7, owning_field_loop_alias_call_unwritten.c 92.3, matrix_value_copy_ptr_wrong.c 75.3, owning_field_loop_owning_local_both_drop.c 74.1, owning_global_store_address.c 72.3, owning_field_loop_global_pointer_free_gp.c 65.5, array_rows_struct_elem_copy_between.c 64.2.

## Task 14: rows registered (nothing run; tests/README header check only: 7 of 7 headers ok; clang -fsyntax-only of the three positives at -Wall -Wextra -Werror, C and C++ as listed: clean)
All new, all untracked, expect rows from the auditor's measured outputs (build/m4.5e2/audit-A2/roundA2-out/*.txt). Lines in the table are the lines of the final files (markers `// <- here`).
| File | Mode | Rows |
|---|---|---|
| tests/memory/ptr_arith_global_rows.c | c23, c++20 | `verified`, `native-ok` (w16: stores through `ga + 2`, `gm[1] + 2`, `gm[1] + 3 - 3`) |
| negative/ptr_arith_global_rows_wrong.c | c23, c++20 | `out-of-bounds @ L18` (`int *q = gm[0] + 4;`, w01); `permission @ L27` (`*q` of `gm[0] + 3`, w03); `postcondition @ L36` and `@ L45` (w17's twins); no #170-D fires in these (offsets inside the object); both int arrays only, no structure global |
| tests/memory/ptr_arith_member_widen.c | c23, c++20 | `verified`, `native-ok` (`gs.a + 2` stepped back, `gs.a + 1`; a structure global only) |
| negative/ptr_arith_member_widen_wrong.c | c23, c++20 | `permission @ L22` (`*q` of `gs.a + 2`, w10); `out-of-bounds @ L27` (`gs.a + 3`, w11; offset 12 is the end of the structure: no #170-D); `postcondition @ L36` (a new wrong twin: `*(q - 1)` against `gs.a[0]`) |
| tests/memory/ptr_arith_scalar_one_past.cpp | c++20 | `verified`, `native-ok` (`&g + 1` stepped back) |
| negative/ptr_arith_scalar_one_past_wrong.cpp | c++20 | `permission @ L18` (`*e` of `&g + 1`, w12); `out-of-bounds @ L23` and `frontend-warning pointer_outside_base_object @ L23` (`&g + 2`, w13: #170-D printed in the auditor's output) |
| negative/ptr_arith_reject_copy_macro.c | c23, c++20 | `rejected cerastes-unsupported_expression @ L22` (`struct Q t = PREV(p);`, PREV as `(*((p) - 1))`) and `@ L31` (`struct Q w = NEXT(p);`, NEXT as `(*((p) + 1))`): pre-registered for edg-backend's fix, so it fails on e2-j2 / e2-jb1 until the fix is in. A sibling file, not ptr_arith_reject_copy_array_member.c: a third header line would have moved that file's rows |
Not pinned, as told: the copy through a pointer local (`r = p - 1; t = *r;`; listed for S9). The positives' unmeasured parts (no probe of `*(q - 1)` on a member/scalar base: w05 is the ga analogue; the member and scalar positives read back through `q - 1`) are pre-registered and the run decides, as in every earlier part. Files with both an int array global and a structure-with-array-member global were avoided: the row pins (ga, gm only), the member pins (gs only) and the scalar pins (g, h, C++) are in separate files.
Not covered: C `&g + 1` on a scalar (the auditor's probes are C++ only), a C `w14`-style `&gs.x + 1`; say if wanted.

## (3 of Task 14) The bound message of `p - i`
No `expect:` line holds message text. Doc examples: `grep -rn "beyond one past\|before the start" doc/modules/ROOT` finds no example file or console block, only two PROSE quotations of the old text: pages/error-messages.adoc line 757 ("forms `p + i` beyond one past the end of the object `p` points into", in the out-of-bounds section) and pages/memory.adoc line 1319 (the same). Both quote the `p + i` form, which keeps its text; they only need touching if the page wants to show the `p - i` form (the orchestrator's pages).

## State
Worktree changes by me in this task: ptr_step_owning_member.c (include, row, Pins), ptr_step_owning_loop.c (row, blank line), the two deletions, seven new Task 14 files. Lane edg's build: no longer needed by me (its output dir ~/cerastes-e1e2/edg/build/e2-t13, e2-t13b). No shell or waiter of mine remains. Next: the Task 14 rows run on the recomposed joined build when told; the ptr_step_* files' header check is in the 3409 above.
