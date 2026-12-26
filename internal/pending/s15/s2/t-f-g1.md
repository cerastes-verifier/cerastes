# Table T-F, Part G1 (test-mutator, 2026-12-26T18:32Z)

[R] Each pin, copied unchanged to `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator/tf/`, run with `cerastes verify` (through `memrun`, Silicon included), c23 and c++20, on the frozen base
(`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/base`, 9e83b3fe0d) and on the frozen g1a (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/g1a`, 700c512348). Outputs: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator/tf/out/`; script `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator/tf/run.sh`.
"Correct" = gcc-16/g++-16 and clang-21 compile it with `-Wall -Wextra -pedantic`, no diagnostic, in both languages (all nine do).

| Pin (tests/memory/negative/) | Plan | Base (both modes; its header) | g1a (both modes) | Correct C and C++ |
|---|---|---|---|---|
| `reject_address_of_const_global.c` | approved flip | rejected `unsupported_expression` L8 | **verified** (1 function) | yes: reads a `const` global through `const int *` |
| `static_local_const.c` | approved flip | rejected `unsupported_declaration` L9 | **verified** (1 function) | yes: returns a `static const int` local |
| `fnptr_cell_reject_const_global.c` | survey | rejected `unsupported_type` L15 | **verified** (2 functions) | yes: calls a `static` `const` function pointer at file scope |
| `fnptr_cell_reject_const_static_local.c` | survey | rejected `unsupported_declaration` L17 | **verified** (2 functions) | yes: calls a `static const` function-pointer local |
| `fnptr_cell_reject_const_struct_global.c` | survey | rejected `unsupported_declaration` L20 | unchanged, same text (a structure: Part G2) | yes |
| `fnptr_kconst_reject_global.c` | survey | rejected `unsupported_type` L12 | unchanged, same text | yes |
| `fnptr_kconst_reject_static_local.c` | survey | rejected `unsupported_type` L27 | unchanged, same text | yes |
| `fnptr_kconst_reject_address_taken.c` | survey | rejected `unsupported_type` L26 | unchanged, same text | yes |
| `fnptr_kconst_reject_array_elem.c` | survey | rejected `unsupported_type` L27 | unchanged, same text | yes |

**For the owner:** two approved flips are at exactly `verified`. **The question is the two survey pins that now verify**,
`fnptr_cell_reject_const_{global,static_local}.c`: record 0078 item 4 names a `const` function pointer of static storage as a read-only block,
so `verified` is the rule's outcome; their header lines change on approval only (nothing was edited). The other five survey pins do not move.

**The rest of the corpus** [R, edg-backend's report 2, not rerun by me]: 6190 `rejected` runs of the base against its `cerastes-g1d`: 8 differ, the four
files above that verify, in both modes; no other. Its 293 `frontend-error` runs were not compared; its binary is not g1a.
