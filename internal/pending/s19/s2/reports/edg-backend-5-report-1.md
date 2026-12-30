# edg-backend-5, report 1 (S19 session 2)

## Outcome
- Tools, c-wt (C6 can go on) and the clang4 lane are ready. Table T-C runs on the lane (eb5-tc), not fetched.
- **2226: the tool crashes (SIGSEGV, both languages, ulimit -s 8192 KB) well below session 1's 1,536 to 2,048 cells: between 384 and 448
  cells for a by-value result or argument.** A limit in cells alone does not stop it: deep nesting crashes under 256 cells.
- **Proposal: 256 cells, and also at most 32 levels of by-value struct nesting.** The depth bound is not in record 0086 item 10 (a):
  that is a change of rule text, yours to decide.

## The crash point (frozen a2, --cerastes_verify_selftest=silicon_timeout, no Silicon; "passes / crashes", step 64 or 32; C23 = C++20 everywhere)
| Shape of the structure | parameter | result | argument | `S s = h();` |
|---|---|---|---|---|
| many scalar members (int) | 1984 / 2048 | 384 / 448 | 384 / 448 | 1984 / 2048 |
| 32 members per inner struct | 1984 / 2048 | 384 / 448 | 384 / 448 | 1984 / 2048 |
| int* members | 1984 / 2048 | 384 / 448 | 384 / 448 | 1984 / 2048 |
| 2, 4, 8 levels of nesting | 1984 / 2016 | 384 / 416 | 384 / 416 | not run |
| 16 levels | 1952 / 1984 | 352 / 384 | 352 / 384 | not run |
| 32 levels | 1920 / 1952 | 288 / 320 | 288 / 320 | not run |
| a chain, one int per level (cells = levels) | accepted to 66 (refused from 68) | 56 / 58 | 56 / 58 | accepted to 66 |

- Deep nesting at few cells: 48 levels with 256 cells crashes, 56 with 224, 64 with 192 and with 128 (result and argument).
- Several by-value arguments do not add up: 2 x 320, 4 x 160 (argument) and 2 x 1024, 8 x 256 (parameter) pass. A limit per structure is enough.
- Not cells at all, refused already: any array member, also 2-D and array of structs (`array values`, decision 0063 item 13), and a union
  (`unsupported_declaration`). So the cells are scalar members, nested structures included.

## Where
Stack overflow in the recursion `viper::expr` (src/viper/emit.cpp:62) over a left-nested `&&` chain of the `requires`/`ensures` of one method
(emit.cpp ~795, from emit() :979, verify_encode). About 2,000 frames of about 4 KB (Debug build). With `ulimit -s 32768` the 448-cell result
passes. gdb: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/q2226/gdb-chain.txt.

## The options
- (a) 256 cells and 32 levels (recommended). Under every measured crash: margin about 1.5 flat, 1.15 at 32 levels. 16 levels would give 1.4,
  but refuses more nestings that may verify today.
- (b) 256 cells only, as the record says: the deep cases still crash (exit 139, not "verified": fail-closed, contrived programs). Record it.
- (c) Print left-nested chains without recursion in emit.cpp: removes this crash rather than bounding it. emit.cpp is in no row of the plan's
  "Who edits what" table, so it is a scope question; whether another recursion lies behind it is not tested. The time limit would remain.
- 512 and 1,024 do not work: results and arguments crash below them.

Not measured: Silicon time at the result and argument positions (session 1 measured the parameter shape only: 40 cells 115 s), so "256
refuses nothing that answers today" is not shown for them. Programs with long contracts of their own were not measured.

## Done beside it
- Tools: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools (snap.sh, memrun, stopours.sh -n, unname.py --test ran); watchdog pid 3793110.
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c-wt at a460cb493d, built; /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c-wt.ready.
- Lane: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/lane.md, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/lane.ready; binaries `a2` (the default of lane_run.sh -b); smoke run exit 0. 13:42Z before: load 17.1/28.0/30.8,
  232 GB available, disk 432 GB free, zombies 0.
- T-C: run eb5-tc, 46 runs (23 programs, C23 and C++20), -j 3, `--timeout=300`; table:
  `ssh matt@clang4.cpp.al 'docker exec s19-lane cat /work/cerastes/build/s19-jobs/eb5-tc/table.tsv'`.

## Open
Part C's encoder half (item 10 (a) and (e)) is not begun; it waits for the number. State: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/edg-backend-5-state.md. No counsel calls.

## Commands
`MEM_RUNNER=1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools/memrun python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/q2226/m.py search members,nested,ptrs param,result,arg,resultuse -j 6` (also `search chain ..`,
`search lv2,lv4,lv8,lv16,lv32 result,arg,param`; one case: `m.py run lv48 result c23 256`).
