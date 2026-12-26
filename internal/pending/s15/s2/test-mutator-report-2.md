# test-mutator, report 2: step 1 run; all 8 outcomes as expected

[R] Frozen base `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/base/cerastes` (9e83b3fe0d), each run through `memrun timeout 300`, outputs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/test-mutator/step1/*.out`, 18:02Z. Both modes (c23, c++20):
- `tests/memory/const_obj_local_ended.c`: verified (3 functions).
- `negative/const_obj_local_ended_scalar_wrong.c`: `permission` at L17.
- `negative/const_obj_local_ended_array_wrong.c`: `permission` at L17.
- `negative/const_obj_local_ended_member_wrong.c`: `permission` at L22.
Each is its header's expect line, one error. The positive's `native-ok`: compiles with -Wall -Wextra -Werror under gcc-16 and clang-21 (compile only, not through the harness).
The four files go with Commit 3. counsel calls: none.

Idle time: the G2 drafts re-read against `interface-notes.md` 1b and table 2 (now 6 positives, 23 negatives; positives compile natively; not run).
- [R] Fixed: the contract draft and its twin had `P.x` in a loop measure, which 0075 item 11 (b) refuses; now literal `3 - i` with `P.x == 3` in the invariant.
- Added: rows 7 to 9 (decay `g.a`, null test, array member copied) and a by-value return in `const_stat_struct_nested.c`; a copy twin; refusal drafts `reject_{compare,arithmetic,bool_array,const_target}` (tags are predictions).
- [I] Least sure: the `ensures` over an array element of a structure result (`copy_of`).
