# test-mutator-b, report 3 (S15 session 1): the drafts and Audit L's tests are in the tree; nothing run by cerastes

Below, `W` is the worktree, `S` = `W/build/s15/s1`.

**Outcome.** The six drafts of items 3 and 4 and 15 new files are in `tests/memory{,/negative}`, nothing staged. Header check 13969 of 13969 [R].
**No cerastes run of any of them**: every outcome, tag and line is pre-registered [I]. clang and g++ (`-Wall -Wextra -Werror`) accept the new
positives in their modes [R]; of the negatives only `..strict_uninit.c` draws a clang warning, which the harness does not compile.

| Asked | Files (`const_obj_*`) | Pre-registered |
|---|---|---|
| item 3 | `local_owning.c`; `local_owning_{leak,freed_twice,wrong}.c` | verified; `leak`, `invalid-free`, `check` |
| item 4 | `struct_copies.c`; `struct_copies_wrong.c` | verified; `check` |
| S2 | `reject_struct_{bool_array,enum_array,pointer_array,marked_member}.c`; `reject_struct_strict_uninit.c` | `unsupported_declaration` (the `bool` one also a by-value parameter); `uninit_unmarked` |
| S3 | `const_expr.cpp`; `const_expr_wrong.cpp` | verified; `check` |
| B1 | `local_loop_reads.c` (alias7, alias6, amt4 as three functions); `local_loop_reads_keep.c`, `local_loop_owns.c` | verified; `permission` at the body's closing brace, both |
| held forms | `local_jumps.c`; `local_jumps_{goto_keep,return_keep}.c`, `local_do_while_keep.c` | verified; `lifetime` at the jump |

**Least sure** (say so if the run disagrees): the two B1 `permission` twins depend on the repair's form (where the error stands, and whether
one row or two at that line are reported); `local_owning_leak.c` (I put the leak at the `return`).
`local_loop_reads.c` differs from the probe in one place: `from_param` ends `return *c;`, since `c` would else be set and never read
without `__CERASTES__`.

**The one run owed, on your word, on the final build:** every `const_obj_*` file and the doc examples in each mode, including finding 1's three
c++20 cases, the four edited pins and `fnptr_cell_reject_const_struct_local.c`. No counsel call. No process of mine is left running.
