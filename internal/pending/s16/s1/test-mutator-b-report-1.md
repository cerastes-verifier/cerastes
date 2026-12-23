# test-mutator-b, report 1 (S16 session 1, lane B, phase 1), written 2026-12-22T16:48:42Z

## Outcome
16 drafts (7 positives, 9 negative twins) are under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/tests/memory/ and pre-registered in
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/prereg.md. Every positive of the 763 shape reports the false alarm on the frozen base in both modes, so each one
exercises the defect. No file under tests/ or src/ was written; git status of the worktree is clean [R]. No process of
mine is left [R: ps].

## The files and their base outcomes [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/before/*.log, summary.txt; both modes identical]
"after" is what the header expects with 19d [I: predicted, not run].

| file (tests/memory/) | O / shape | base | after |
|---|---|---|---|
| heap_loop_null_root_receiver.c (F1) | local p, x = malloc | permission L35 | verified |
| negative/heap_loop_null_root_receiver_vacuity.c | check inside the body on the p == null path | permission L35, check L37 | check L37 |
| negative/heap_loop_null_root_receiver_null_write.c | p->b without the test | null-dereference L32 | same |
| negative/heap_loop_null_root_receiver_alias_freed.c (new twin of ..._nonnull.c) | x = &p->b, p not null, *x after free(p) | permission L31 | same |
| loop_null_struct_param_cell.c (no heap call) | param o, param x | permission L25 | verified |
| negative/loop_null_struct_param_cell_wrong.c | false check after | permission L26, check L29 | check L29 |
| loop_null_struct_param_local.c (N6) | param o, b = get() | EXIT 3 + permission L28 | verified |
| negative/loop_null_struct_param_local_wrong.c | b == n | EXIT 3 + permission L28, check L34 | check L34 |
| loop_null_struct_param_char.c | char member | permission L25 | verified |
| negative/loop_null_struct_param_char_wrong.c | false check after | permission L26, check L29 | check L29 |
| loop_null_struct_param_two.c | two null params | permission L24 | verified |
| negative/loop_null_struct_param_two_vacuity.c | check on the both-null path | permission L24, check L32 | check L32 |
| loop_null_struct_param_loaded.c | loaded **pp before local b | permission L28 | verified |
| negative/loop_null_struct_param_loaded_wrong.c | false check after | permission L28, check L34 | check L34 |
| loop_null_struct_param_global.c | global g beside null param o | permission L27 | verified |
| negative/loop_null_struct_param_global_wrong.c | false check after | permission L28, check L31 | check L31 |

Twins: every new positive has an error twin in both modes; ..._nonnull.c (which loses its only twin to F1) gets
alias_freed. The ..._declared_after.c tests are untouched. The harness has not parsed these headers yet (the files are
outside tests/): run_tests.py --check-headers is phase 2.

## Surprises, quoted
1. Exit 3 on the base (loop_null_struct_param_local.c, c23; the twin the same) [R]:
   `cerastes: error: Silicon reported not.wellformed at line 128 of the program, which the position map does not
   explain: Contract might not be well-formed. There might be insufficient permission to access v_b__2.d_int
   (program.vpr@128.15--128.387)`
   Line 128 of /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/vpr/loop_null_struct_param_local.c23.vpr is the user invariant's flag chain (`i == 0 ||
   *b == i - 1`): its arm reads `b.d_int` under `kd_h2 > none` alone while b's place is off (receiver guard) [R].
   So on the base a user invariant that reads a cell whose place is off ends in the internal check, not in
   `permission`: fail closed, older than S16, not lane C's shape. For this program 19d turns the place on, so it
   should verify [I]. I would keep the value invariant (it shows the value is carried) and leave a line for m8 only
   if the il-analyst sees another way for a place to be off under such an arm.
2. A negative twin reports the false alarm AND its check on the base (more than one error per method); I had
   predicted the permission alone. The expect lines are for after 19d and name the one row each.
3. The first loaded draft also reported `permission L17: the contract of `f` returns `**pp` on a path where its
   `requires` did not take it` (your note 3, il-analyst-b's l2). Both loaded files now end with
   `CERASTES_ENSURES(cerastes_owns(*pp))`; line numbers did not move; the reason is in their headers (question 160).

## Pinned false alarms in the set, for the Silicon set's first runs
Method: tools/receiver_count.py over no-Silicon Viper (the frozen base, the regeneration hook) of the 81 files under
tests/*/negative, tests/long and doc examples that say "false alarm", plus 22 more negative files with a loop that
speak of a limit [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/fa-lists/, fax-lists/]. NOT the full 122: S/base's regeneration was still running, so
cross-check S/lists/vb-list.txt (all negatives in it) when edg-backend has cut it. 9 files match: F1; its
declared_after_wrong twin (residual form; error list: check @ L37); and these 7, all text-only form (member or plain
pairs), which must keep their lists exactly:
- tests/long/memory/negative/owning_global_leaf_replace_member_false_alarm.c (long, timeout: 1080): invalid-free L45, invalid-free L45, invalid-free L45, uninitialized L45, lifetime L51, permission L57, permission L57, permission L57, permission L57, leak L58, permission L58, permission L58, uninitialized L58, uninitialized L58
- tests/long/memory/negative/owning_global_leaf_replace_struct_false_alarm.c (long, timeout: 1320): invalid-free L47, invalid-free L47, invalid-free L47, uninitialized L47, lifetime L53, invalid-free L54, leak L60, permission L62, permission L62, permission L62, permission L62, leak L63, permission L63, permission L63, uninitialized L63, uninitialized L63
- tests/memory/negative/heap_loop_replace_false_alarm.c: invalid-free L36, leak L39, permission L39, permission L39, permission L39, permission L39, invalid-free L41, invalid-free L41, leak L43
- tests/memory/negative/heap_loop_swap_false_alarm.c: lifetime L33, lifetime L34, invalid-free L38, invalid-free L39, invalid-free L39, leak L41
- tests/memory/negative/owning_field_loop_alias_no_invariant.c: invalid-free L29, invalid-free L29, leak L35, permission L35, leak L36, permission L36
- tests/memory/negative/struct_array_loop_owner_member_reassign_false_alarm.c: invalid-free L36, invalid-free L36, leak L39, permission L39, permission L40, leak L41
- tests/vlibc/negative/vlibc_alloc_loop_replace_false_alarm.c: invalid-free L37, invalid-free L37, invalid-free L37, leak L40, permission L40, permission L40, invalid-free L42, invalid-free L42, leak L44
(owning_field_loop_alias_no_invariant.c says it is not a false alarm; it is in the set all the same.)

## Not done / notes
- Not run: any "after" outcome, run_tests.py on the drafts, --check-headers, mutation lane, the lint.
- 16 files where the plan says about 13: the global pair was added at your message.
- Drafts compile with gcc and clang, -std=c23 and c++20, -Wall -Wextra -Werror (native-ok) [R].
- By reading, not run: a build that dropped the receiver conjunct altogether would turn alias_freed's `permission`
  into an internal check (two places on p->b), and the verified heap_loop_member_alias.c would fail too.
- Base run times 9 to 80 s per file and mode on the loaded machine.
