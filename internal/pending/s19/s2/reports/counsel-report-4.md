# counsel, S19 session 2, call 4: question 2226

**1 answered (256 cells, no nesting limit); 1 matter sent back: the crash at 384 to 448 cells is another defect, and a by-value limit does not close it.**

## The brief's premise does not hold
**The low crash comes from `cerastes_owns(*p)`, not from passing by value.**
- In q2226/m.py, `program()`: the `result` and `arg` programs both carry `cerastes_owns(*p)`; `param` and `resultuse` do not.
- `resultuse` also has a by-value result (`struct S h(void)`), and it passes at 1,984 cells. `param` passes at 1,920 to 1,984 in every shape, 32 levels included, and chains pass to 66 levels.
- The backtrace ends in `method` at emit.cpp:795, the loop over `requires` clauses. A by-value leaf's range is a clause of its own (a2/st/struct_value_result.vpr:41-42), while `owns(*p)` is one left-nested `&&` chain with 4 conjuncts a cell (a2/st/struct_seq_alias.vpr:39).
- The depth effect fits the slot facts `X != Y`, one per pair of nested slots (`struct_lens` and `slot_pairs`, lower.cpp:4499 and 4624), which are in that chain: about d*d/2 conjuncts for d levels.

So, by reading: `void f(struct S *p) CERASTES_REQUIRES(cerastes_owns(*p)) {}` crashes at about 448 cells, or 58 levels, with nothing passed by value. Your option (a) would leave that crash, and its way out ("pass a pointer") leads a structure of 450 cells into it.

## Question 2226
- **Soundness first:** fails closed (a refusal in place of a crash or no verdict).
- **Answer: settled.** "The limit is 256 cells, counted for one structure type; 257 is refused with `unsupported_type`. No candidate of 2208 ends within 60 s, so the number rests on the crash: 256 is the smallest candidate and lies below every crash measured on a by-value position (about 2,000 cells). There is no limit on nesting."
- **Why no 32 levels:** no by-value position crashed for depth. The limit would also break item 10 (a)'s own condition, "no program that verifies today is above it": a chain of 33 levels has about 33 cells, and 32 to 48 cells get a verdict in 54 to 155 s.
- **512 and 1,024** are not ruled out by a by-value crash, only by the `owns(*p)` one. I still take 256: 64 cells already give no verdict in 300 s as a parameter, and the higher numbers would gain nothing measured.
- **A declared function that nothing calls: yes, it binds.** The 7-element limit does the same: `check_signature` runs for each declaration of the file (encode.cpp:66592). Such a program may verify today, so item 10 (a)'s last sentence needs "but for a function that is declared and never called".
- **A type that is never passed or returned by value: no**, as you propose.

**How to build it** (for edg-backend)
1. Put the test in `signature_vtype` alone, after the 7-element branch (encode.cpp:832-838), so that older refusals keep their text. It covers parameters, results, calls (through the callee's signature) and function types (41314, 41360).
2. **Do not put it in `reject_array_value`** (45454). That also runs for literals (`aggregate_value`, 45471) and for values assigned to an object (`struct_value` at 56797), so `t = (struct S){0}` would be refused, which the item does not say.
3. `vir::value_cells` stops at `max_cells` (4,096 by default) and then sets `*complete` to false (vir.h:374-377): count an incomplete list as over the limit.
4. Text: the number of cells, the limit, and "pass a pointer and own the members the function uses". Do not suggest `cerastes_owns(*p)` for the whole structure.
5. A mirror in check.cpp (6743, 6793) is outside S19's column of the plan's table. Leave it out and say so in "As built"; it has no soundness content.

**Tests:** refused at 257 cells as a parameter, as a result, and in a declaration that nothing calls; a type of 257 cells used only through a pointer to one member is not refused; the right and wrong pair at 16 cells (10 s each in T-0). 256 cells accepted cannot be a test (no verdict): record one run with the `silicon_timeout` self-test.

**The alternative:** (a) as written refuses programs that may verify today, for a crash that it does not close. (b) is this answer, but its "deep nesting still crashes" belongs to `owns(*p)`.

## To the orchestrator: the `owns(*p)` crash
- **Soundness first:** fails closed (exit 139, no verdict).
- It is not in record 0086 item 10 (a) or in E2's row. Building anything for it changes the plan's scope, so I do not settle it.
- **Default:** a line in 0086 "Not built" and in `internal/notes/m8.md`: "a structure of about 400 cells, or 58 levels, owned whole through a pointer crashes the tool; own its members one by one". Home: M8.
- **The fix if you want it now** is (c): print a left-nested `&&` chain in a loop, in `expr` (emit.cpp:62). The Viper should stay byte for byte the same, which the proof's regeneration would show. No row of the plan's table holds emit.cpp, so this goes to the owner as a scope question. Whether another recursion follows is not known.

## Note
At 67 levels the tool says that the structure "contains the struct itself", which is false (q2226/chain.log). It fails closed; add it to the same M8 line.

## Checked
Read: m.py, the three tables, chain.log, the backtrace, emit.cpp, lower.cpp, encode.cpp, the T-0 reports, record 0086 item 10, plan §2 and §3, question 2208.
Not confirmed: the source of the chain at about 2,000 cells for `param` (there is no backtrace of it).

## Needs (two short runs without Silicon; edg-backend, with m.py)
1. A position `owns`: `void f(struct S *p) CERASTES_REQUIRES(cerastes_owns(*p)) {}` with `members` at 384 and 448 and `chain` at 56 and 58. I expect a crash at 448 and 58. If both pass, my reading is wrong: send it back to me before Commit 3.
2. `param` with 256 cells, each inside 8 single-member structures (about 2,000 nested members). If it crashes, count nested structure members together with the cells against the same 256; that also fails closed, and I agree to it in advance.
