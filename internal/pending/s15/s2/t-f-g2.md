# Table T-F, Part G2 (test-mutator-c, 2026-12-26T19:36Z)

[R] Each pin, copied unchanged to `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator-c/tf/`, run with `cerastes verify` (through `memrun`, Silicon included), c23 and c++20, on the frozen base
(`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/base`, 9e83b3fe0d) and on the frozen g2a (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/g2a`, sources at 19:32:55Z, `SHA256SUMS` checked). Outputs: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator-c/tf/out/`; script `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator-c/tf/run.sh`.
"Correct": the four flipped programs compile with gcc-16, clang-21, g++-16 and clang++-21 at `-Wall -Wextra -Werror` (their `native-ok` positives). The `fnptr_kconst_*` pins were not compiled natively by me.

| Pin (tests/memory/negative/) | Plan | Base (both modes; its header) | g2a (both modes) | Outcome |
|---|---|---|---|---|
| `reject_struct_global_const.c` | approved flip | rejected `unsupported_declaration` L12 | **verified** (1 function) | flipped |
| `reject_struct_static_const_local.c` | approved flip | rejected `unsupported_declaration` L14 | **verified** (1 function) | flipped |
| `fnptr_cell_reject_const_struct_global.c` | survey, question 1526 | rejected `unsupported_declaration` L20 | **verified** (2 functions) | flipped (1526: exactly `verified`) |
| `fnptr_cell_reject_const_struct_local.c` | survey, question 1527 | rejected `unsupported_declaration` L29 | **verified** (3 functions) | flipped (1527: exactly `verified`) |
| `fnptr_kconst_reject_global.c` | survey | rejected `unsupported_type` L12 | unchanged, same tag and line | stays |
| `fnptr_kconst_reject_static_local.c` | survey | rejected `unsupported_type` L27 | unchanged, same tag and line | stays |
| `fnptr_kconst_reject_address_taken.c` | survey | rejected `unsupported_type` L26 | unchanged, same tag and line | stays |
| `fnptr_kconst_reject_array_elem.c` | survey | rejected `unsupported_type` L27 | unchanged, same tag and line | stays |

**The rest of the corpus** [R, edg-backend-b's report 1, not rerun by me, on its own binary `cerastes-g2c`, before il-analyst-l-b's lowering]: 6190 rejection runs: 16 differ, all now `exit 0`: G1's four files, the two approved G2 flips, the two `fnptr_cell_reject_const_struct_*`.
