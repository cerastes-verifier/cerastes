# test-mutator 1 (S15 s7): the audit set for Part W
T = S/test-mutator. **Full table (program, intent and expected row with line, reaches the atom's own rows): T/table.md** (89 rows).
All 89 (T/m: 45, T/p7b: 44) get past the front end on S/frozen/base and on Part W. Expected rows are by reading, not run (spot checks below).
Part W binary for the .vpr: a copy of W/build/cerastes of 17:19:36 local (sha 379ad4fa7f1a, lower.cpp of 17:18:52), in T/bin-live. No S/frozen/w4 existed. Redo on a snapshot: T/probe.sh S/frozen/w4 T/m-w4 T/m/*.c ; python3 T/analyze.py T/m-w4 T/p7b-w4.
Each program's first line: right/wrong, the expected category (matrix: with line). Generators: T/gen.py, T/gen_p7b.py. Runners: T/probe.sh (no Silicon), T/run.sh <binset> <out> files (Silicon, 2 at a time, memrun).

## The atom's own rows: which programs reach them (guard not `q != q`)
| reach | matrix T/m | T/p7b |
|---|---|---|
| **yes**, no guard | g_H_int g_M_int w_H_F{1,2,3,5,6}_int w_M_F{1,2,3,5}_int (11) | g801 g803 g809_box w801 w801b w802 w803 w804 w804b w805 w808_box (11) |
| **while c differs** (entry value, q, other local) | w_H_F4_{int,tag} w_M_F4_{int,tag} w_S_F4_int (5) | g817 w806 w807 w814_w w819 (5) |
| no at run time (c is the object the guard's place names) | all g_I/g_S/w_I/w_S except F4, g_H_tag, w_H_F{1,2,3,5}_tag (23) | every `_h` program, g821 g822 g824 w821 w822 w823 (18) |
| no, guard `q != q` | g_M_tag w_M_F{1,2,3,5,6}_tag (6) | every `_w` program, g809 w808 w824 (10) |
The auditor should run the first two rows first.

## Why, and the limits of this set
- A block held by a pointer **local** gets a heap-block place keyed on that local, so `owns(*c)` is void. The unused declaration of `make` in p7's header was enough to void every `cur()` program; p7b strips unused declarations.
- `b.it = malloc(..)` (a member of a local struct) has no such place: that is how M int and the `_box` programs reach the rows. It does not carry `cerastes_owns_block` into the body.
- **No right program found whose `const int tag[2]` atom rows run**: a const array member atom is refused through `b.it` (message below), so a local pointer (void) or a global (`g_rec`, void at run time) is all there is.
  Only the F4 programs (c re-pointed) keep the tag rows non-void.

## Forms the checker refuses (skipped or replaced)
1. Bodiless `curr` ensuring `owns(*r)` over `const int tag[2]`: the refusal the briefing names. p7b: `_h` (returns static `g_rec`) and `_w` (mallocs, ensures `owns_block`, so at `write`; the store programs w811/w811b there claim the old value instead).
2. `owns(b->arr[0])` for a loaded pointer: "a range atom's or an element atom's base over something other than a pointer parameter in a contract". Replaced by `owns(*b->arr)`, `c = &b->arr[k]`.
3. Loop `owns(*b.it)` over a struct with an array member: "`cerastes_owns` written in a loop invariant on a structure with an array member .. reached other than directly from a ..". M tag uses a local.
4. Bodiless `ensures cerastes_reads(*r)` over `rec` with no `reads` in `requires`: refused; F4 re-points to a parameter `q` held by `reads`.
5. `cerastes_forall` over `p->tag` ("an argument of a quantifier of the array member `tag` .."), and `is_pos` with a `requires`: g824/w824 state the two cells instead.
6. Curr that returns `h->r` without saying so: passes the front end, but the loop asks `h->r->tag`, which the call took (next section), so the form is dropped.

## Seen on the base too (not Part W; fail closed; for the orchestrator)
- A call that takes a parameter's loaded pointee and returns it under another name: "this loop begins without the permission to every element of `h->r->tag`" on a right program; same without `const` (T/probe3/htag*.c).
- A heap block at `write`: a loop that writes an `int count` forgets `const int id` (`check` fails on a right program), base the same (T/probe3/mbox*.c, mlocal.c). The record's "kept" does not hold for a block at write.
  The matrix therefore has `long count`.

## Silicon runs (about 25, more than the five asked: two right programs failed and I traced them). **No wrong program verified.**
Final set on Part W: verified g_H_int g_M_int g_M_tag g_S_int; refused as expected w_M_F3_int (`check` L27), w_{M,H,S}_F4_int and w_M_F4_tag (`permission` at the closing brace, where back-edge rows are reported).
Not run: g_H_tag, g_I_*, every p7b program.

## Prepared, not run
- Mutants: T/mut-w/order.lst (Part W's 14 must-fail tests, all with twins). `T/mut-w/prep.sh w4` (keeps their .vpr with the snapshot's binaries into mut-w/vpr), then `MEM_ONE=16G S/tools/memrun bash T/mut-w/lane.sh` (3 jobs; resumes).
- Contracts: `T/sweep.sh` = run_contracts.py --sweep --level 1, 2 over T/sweep.lst (7 tests and doc example const_member_loop.c). The C-only heap tests are not sweepable (no c++20 mode); const_mem_loop_owns_decl_* have no main.

Counsel calls: none. No repository file written outside build/.
