# soundness-auditor O5, re-read of O4's repair (S21 session 1, p3 c7cf967a0e -> p4 b3bc305668)

S = .claude/worktrees/s21/build/s21/s1, D = S/auditor-O5, L = S/p4-wt/src/vir/lower.cpp. Lane: `D/run.sh <list>` (F=base|o10, LIMIT=600); here: `D/loc.sh <list>` (frozen base, p3, p4, 280 s). Logs D/res/<name>.<build>.<mode>.log, all lines D/results.txt.

## Verdict: BLOCK

**No wrong program verified** (9 run on the fix, C23, all refused, exit 1). **The block is a new exit 3: three right programs that the base verifies end as an internal error on p4** (x7, x7m, x8). There are two causes. One is in this fix (B7); the other is older in Commit 2: p3 gives it too (B8).
The class of question 2308 is again too narrow (question 2 below). That part fails closed and goes to the owner.

## Blocking

| # | Program (D/x/) | base | p3 | p4 |
|---|---|---|---|---|
| B7 | `x8_global_inner_reset.c`: static `g`, `g.b` null; the outer loop has a dead `free(g.b->x)`; an inner loop does `if (g.b != NULL) { break; } g.b = NULL;` | verified (C23) | exit 3 (by B8) | **exit 3** (C23, C++20): "cerastes bug: Loop invariant nul_0__0 ==> .. might not be preserved" |
| B8 | `x7_global_inner_drop.c`: the inner loop does `if (g.b != NULL) { free(g.b); g.b = NULL; }` | verified (C23, C++20) | exit 3 | **exit 3** (C23, C++20): "Silicon reported if.failed at line 700 .. which the position map does not explain" |
| B8 | `x7m_local_inner_drop.c`: the same with a local structure | verified (C23) | not run | **exit 3** (C23) |

- **B7, cause (L:39362).** For a loop inside, `may_fill_cell` asks `w.globals` and `w.fields`. A write of a global structure's member by name is in neither: `note_global_member_write` (L:32416) puts it in `w.gleaves`. So `path_stays_null` holds, the ghost is emitted, the inner loop forgets `g.b`, and the conjunct fails as an `internal` row. The local twin (x8l) gets no `nul_`. g1 and g1b (base exit 1, p4 exit 3) are the same hole.
  **Repair:** also count any `w.gleaves` entry whose first is the root global, as `site_global_written` (L:39664) does.
- **B8, cause.** At the end of an iteration the token row of the taken-in closure (`token_held`, L:10807) is `perm(tok) != write || !tok`. Silicon refuses the read of `tok`, and the map has only `assert.failed` for that row. No `nul_` is involved.
  **Repairing B7 alone does not cure x8:** without the ghost it fails as on p3, by B8. Either the row's `if.failed` is mapped to the row's own category (then all three are a false `leak`/`permission`, exit 1), or the closure stays out where a loop inside may write a pointer of the path (by reading: the base's lowering, so they verify). Neither is built or measured.
- Any other failure of a `nul_` conjunct would be exit 3 too, never a user's error (`auto_invariant`, L:33892). I found no second route: x9, x10, g3 and the callee forms x5, x6 do not reach one.

## Runs (C23 unless said)

| Program | base | fix |
|---|---|---|
| **Wrong** w/s1_checks (5 wrong checks), s2_exits (6; `continue`, `break`, `goto`, `return`), s3_do (3), s4_nested (4) | not run | every one of the 18 `check` lines reported |
| w/w1_alias_store (`struct leaf **pb = &a.b`), w3_struct_copy | not run | `permission`, `invalid-free`, `leak` |
| w/w2_callee_silent (contract does not say what it stored) | exit 1 | `leak @ 13, 32, 33` |
| x/x5_reads_back, x/x6_eaten (callee keeps part or all of the cell) | exit 1; exit 3 | `permission @ 32`, `leak @ 33` (both) |
| w/w4_memcpy, w5_cast, w6_union | rejected | rejected (exit 2) |
| **Right** r/e6_exec_other_shared | verified (C23, C++20) | `leak @ 31`, `invalid-free @ 32` (C23; C++20 exit 1) |
| r/a5_callee_keeps_cell | verified | `leak @ 35` |
| r/e5_exec_other_pointer | verified | `leak @ 29` |
| r/h1c_other_name_value | verified | `check @ 28` (C23; C++20 exit 1) |
| r/h1e_dead_free_value | verified | `check @ 29`, `permission @ 29` |
| r/a2_dead_refill_drop_after | verified | `leak @ 27` (the function's end) |
| r/h1d_other_name_free, x/x9_global_inner_other_leaf | verified | verified |
| x/g3_inner_reads_parent | not run | verified |
| r/e1, e1b, e2, e2b, e3 (the value of the member itself is loaded and runs), r/h1, h3, a3, a4, x/g3b | exit 1 | exit 1 |
| x/x10_local_inner_other_var | exit 1 | `lifetime @ 37` (a fault of my program: `*pv`; two `nul_` ghosts, both proved) |
| x/x7l, x8l (local, `g.b` not dropped after the loop) | exit 1; not run | exit 3 by B8 (both) |
| x/g1, g1b, g2 | exit 1, exit 1, not run | exit 3, exit 3 (B7), exit 1 |
| i/ the same with an invariant about the member: a5i, e6i, h1ci (it also says `*a.b->x == 5`), x8i (`g.b == NULL`, in both loops) | not run | verified |
| i/x7i (`g.b == NULL \|\| g.b->x == NULL` in the outer loop only) | not run | `permission @ 31` |

Run natively under ASan (with LSan) and UBSan, clean: e5, e6, h1c, h1e, a2, a5, x7, x8, x9, x10. Not run natively: x7m, h1d.

## Answers

1. **Soundness: nothing found.** `nul_` is assigned once, before the loop, and is named only in its own conjunct (counted in s1 to s4); that is an ordinary Viper invariant, proved at the entry and at every back edge; there is no `inhale` or `assume` in the Viper I emitted. A wrong static test can therefore not make a program verify. No head I tested is contradictory: all 18 wrong checks fail, at the head, in the body, on each exit and after the loop. The changed "used" test only leaves more closures out.
2. **Right programs: yes, beyond the *Limit*.**
   - **An executed load can be there, in a program with no dead code at all:** e6 (`**pc = i;` with `int **pc`, class B) and a5 (the same, and a callee that gives the null member back unchanged, class A). What runs is a load of **another** `int *` through a pointer. Where the member itself was loaded for its value in code that runs, the base refused all five that I tried (`lifetime`); a comparison is not a use.
   - **"Frees or replaces the structure around it" is false:** h1c and h1e free and replace nothing (h1c has no dead code either). The loop takes the block, forgets its value, and the other name can no longer use it afterwards. In a2 the structure is freed only after the loop.
   - **"A false `leak` at its end" is false:** also `check`, `permission`, `invalid-free`, and a `leak` at the function's end.
   - **For a user:** "A right loop may be refused if it writes an owning pointer, or by name any variable whose address was taken, and loads, in code that never runs too, a deeper owning member (`a.b->x`) or any other pointer of that type through a pointer, where that member is null at the start but the loop (a store, a function given the member, a loop inside) may change it as far as cerastes can see, or where the member's block is also held under another name. You then see a false `leak` at the end of the loop or the function, or a false `check`, `permission` or `invalid-free` where the other name is used after the loop; an invariant that says what the member is (`a.b == NULL || a.b->x == NULL`, or `a.b->x == q`) often repairs it." (Measured: it repaired a5, e6, h1c and x8, not x7.)
3. **Exit 3:** B7 and B8.
4. **Text that does not say what the code does:**
   - Record, *Limit*: "loads the member" (any pointer of its type through a pointer), "frees or replaces the structure around it", "a false `leak` at its end", and "may also store something else" (a callee that changes nothing and an inner loop count too).
   - Record, *Stays null*: "no inner loop assigns the path's start .. or writes a field of that type": not asked for a global structure's member (B7). It also leaves out that a site with a user's guard, or merged with an owner, gets no ghost.
   - doc/modules/ROOT/pages/memory.adoc: "where code that never runs would give the member behind it a new block": a5 and e6 have no such code.
   - internal/notes/m8.md, "From S21": the same narrow class.
   - encoding.md, "A closure below such a block": holds as written; `path_stays_null` is not described for inner loops.
5. **What no test would notice losing** (by the test names, their headers and the self-test cases; no mutant was run):
   1. The inner-loop clause of `may_fill_cell`: no case has a loop inside. x8 and x7m are the pins.
   2. A callee that may fill a cell of the path (`callee_may_store` in `may_fill_cell`): the Fill cases test only "used", with the closure out. w2 or a5.
   3. A store through an alias of a path pointer: the exclusion by `value_reaches`. w1 has no ghost, so a smaller one is needed.
   4. A reachable head with `nul_`: a wrong `check` after `continue`, `break`, `goto` and `do`. s2 and s3.
   5. Class B with nothing freed: h1c, as a pinned false alarm.

## Not done
p3 on x7m; the base on the wrong programs except w2, x5, x6 (none verified on the fix); C++20 except where the table says; the corpus, the lints, the self-test and mutants. Two of my waiting shells matched their own command line and were stopped through stopours.sh (groups 1413279, 1464580). Nothing was written outside D.
