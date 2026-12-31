# test-mutator-7, report 1: tests for the F4 repair

**Outcome.** 8 new files (4 right programs, 4 twins) in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/f4src/tests/memory/. All 16 runs on the frozen base met
their expect line in both modes; each twin printed one row, at the line reasoned beforehand.
**One risk:** `moved_in_scratch.c` would be refused by the repair as the audit proposes it (first item below).

| file (tests/memory/, prefix owning_field_loop_) | expect | base c23 s | base c++20 s |
|---|---|---|---|
| moved_in.c | verified, native-ok | verified 26.4 | verified 29.5 |
| negative/moved_in_unfilled.c | error uninitialized @ L29 | as expected 39.9 | as expected 36.5 |
| swap.c | verified, native-ok | verified 46.2 | verified 35.1 |
| negative/swap_unfilled.c | error uninitialized @ L29 | as expected 29.3 | as expected 29.4 |
| store_in_expr.c | verified, native-ok | verified 5.4 | verified 5.3 |
| negative/store_in_expr_elsewhere.c | error uninitialized @ L30 | as expected 6.8 | as expected 7.6 |
| moved_in_scratch.c | verified, native-ok | verified 48.3 | verified 61.0 |
| negative/moved_in_scratch_unfilled.c | error uninitialized @ L31 | as expected 65.3 | as expected 76.3 |

Times were taken at load about 20, with other runs beside them.

Commands: `. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/base-wt/build/env.sh`, then `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/tools/memrun /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/frozen/base/cerastes verify <file> --std=<mode> --timeout=280`
(scripts /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/test-mutator-7/run.sh, run2.sh; log /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/test-mutator-7/runs.log). `run_tests.py --check-headers` by absolute path: exit 0, 16636 of
16636 headers ok, 0 orphan goldens, 1 directory skipped. The four right programs compile with gcc, g++, clang, clang++
under -Wall -Wextra -Werror (by hand, not through the harness). The list (f4-list.txt plus 8): /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s1/test-mutator-7/list.txt.

## Open (yours)
1. **moved_in_scratch.c and the audit's repair.** Its loop calls `malloc` (`free(x)` right after), stores through no
   pointer and moves a filled block in. Under the audit's clause (b) its flag starts false, so by reading it becomes
   `uninitialized` at the read: the case the audit says (b) "leaves". The base verifies it (measured). Its twin's row
   would then move from the closing brace to the read. Either the repair covers it, or this pair becomes a pinned false
   alarm, which changes two expect lines before the commit and needs the owner's acceptance per the advisor's N1. Not mine
   to decide. Not run on any repaired build (none existed).
2. **store_in_expr_elsewhere.c** relies on a repair that counts any expression store of `int` through a pointer value
   (`*w = i`), as clause (a) does. A repair that asks which block the store can reach would move its row to the read line
   (by reading).

## Corrections to the briefing
- Twin 3: the block is read after the loop, but the base's row is at the loop body's closing brace (the flag's back-edge
  row), not at the read. The same holds for the other three twins.
- `w21` was not used as it stands: it has no store of an `int` by name in the loop, so by reading its flag is true with
  and without the change. The twins keep `s.n = i` and differ from their right program by the missing fill only
  (twin 3: `*w` for `*s.data`).

## Machine
My first batch did not check for the second place. It was cut off by my own 230 s timeout during `swap.c` c++20 (not
measured then, rerun). When I looked afterwards, il-analyst-F4b had two runs live, so the row may have had three runs at
once for part of that batch. The second script waited for a free place before each run. Nothing of mine was left running.
No counsel call. Not run: the new files through run_tests.py, mutation, clang4.
