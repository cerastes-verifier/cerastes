# Audit U: record 0073 item 18, snapshot v1 (f4946b9c57) against f1 (65a6b349f9) and base

Soundness-auditor (Opus), 2026-12-24, 16:36Z to 17:25Z. [R] = run or read this session, [I] = inferred. Programs: `audit-u/p/`, outputs: `audit-u/out/<file>.<std>.<binary>`, per-function table: `audit-u/final.c23.txt`.

## Verdict: SOUND as far as tested; nothing blocks for soundness. Two tests of the snapshot fail as written, and there is one regression to decide
- **No wrong program verified** [R]: 92 wrong functions in C23 and 15 of them again in C++20, every one refused. A few stop at an earlier error than the one aimed at (`a1w`: `permission` at the write, before its leak).
- No exit 3 and no `internal` error in any run [R]. The diff adds no inhale, assume or axiom [R].
- 63 correct functions verify (one helper is counted three times). 10 marked correct are refused: 3 are the regression U-2, 4 are limits with the same outcome on the base, 3 were my own mistakes (`d2d` really leaks; `d3c` and `e1h` have a contract that reads inside a list).

## Blocking for the landing (no soundness content)
**U-1. Two of the snapshot's own tests do not get what their headers say.** [R]
- `tests/memory/negative/own_via_limit_cast_chain.c` expects `permission @ L22`; v1 prints **verified** (exit 0, C23). The front end drops the cast that adds `const`, so the chain is opened (C++20: the same `unfold` is emitted; not run in Silicon).
  The claim behind it has no program: a cast to the same type and one that adds `const` are both opened; `(void *)` and casting `const` away are `unsupported_expression`. So "through a cast" is wrong in record 0073 "Not built" and in `memory.adoc` ("Reported although correct": "a cast"). The wording "a cast that changes the type" is wrong too: adding `const` changes it.
  Fix: make the test a positive, and drop "a cast" from both texts.
- `tests/memory/negative/own_via_unset_link_beside_lists.c` expects one error; v1 prints three at L23 (`null-dereference`, `permission`, `uninitialized`), as il-analyst-b reported. `tests/README.md:86`: the errors must be exactly those listed.

## Should fix
**U-2. A correct program that the base verifies is refused, with a false text.** Fails closed. `p/g2_flag_natural.c` (natural form), `p/g1_written.c` `g1e`, `g1f`. [R]
```c
struct node *n = malloc(...); n->value = 1;            // n->next is written only if `have`
if (have) { m = malloc(...); m->next = NULL; m->value = 2; n->next = m; }
int v = have && n->next->value > 0;
CERASTES_UNFOLD(cerastes_owns_block(o));               // o: another list, held and closed
```
| | base | v1 |
|---|---|---|
| `g2a`, `g1e` | verified | `permission`: "unfolds the list `o` owns, which this function does not hold" (C++20 too for `g2a`) |
| `g1f` (written `CERASTES_FOLD(o)`) | verified | `permission`: "folds the list `o` owns without holding the list `o->next` owns" |

- *Cause* [R]: where `have` is false the unset link has an arbitrary value, which may be `o`; the guard then holds and opens `o`. Hand-overs repair this (the fold on demand); a WRITTEN `fold` or `unfold` does not. An unset VARIABLE has no such alarm (`p/g3_unset_var.c`, verified on the base): lowering starts it at `null`.
- ***The advisor's fallback (Q4 (b), the flag conjunct) does not cure it*** [R]: `fix/g2_flag.vpr`, the emitted file with `perm(D) > none && D` added, fails at the same row. `malloc`'s contract gives the flag's permission and never says that the flag is false.
- With the read's path condition in front of the guard (`have && ...`, `fix/g2_have.vpr`) it verifies [R]. That needs the condition in the reader or the lowering.
- *Recommendation:* do not add the flag conjunct. List it as a limit in record 0073 item 18 and `memory.adoc`, with `g2a` as the pinned test, and leave the path condition to M8. Your decision: it is a regression against the base, though no program of the corpus has it.

**U-3. `memory.adoc` gives advice that is refused.** "in a loop, through the first link of a structure (`s->head->value`; copy `s->head` into a local)". [R]
- Copied in the loop's body (`p/n1_copy_inside.c`) or before the loop (`p/n2_copy_before.c`): both `unsupported_statement` (the local's `unfold` makes the loop a predicate loop).
- What works: copy before the loop AND hold the local's list in the invariant (`p/n5_held_local.c`, verified), or read the value before the loop (`p/n4_value_before.c`, verified). Say one of these.

## Notes
- **U-4.** A link assigned in the statement that reads through it (`n->next = m, n->next->value = 1;`, `a1b`) is `permission`, on the base too. "Not built" and the page name only a VARIABLE assigned in the statement.
- **U-5. Time.** At a load of 55 to 75, one function with `t->left->right->value = 0` took 97 s; the same with locals 96 s, so the chain itself adds nothing there. Tree recursions with two links open (`b3a`, `b3b`) gave no verdict in 300 s. I did not run these on f1 or the base, so I cannot say how much is Part F's.
- **U-6.** The checker does not ask that the root's own `unfold` stands before a chain's, nor does it see the `switch` rule (il-analyst-b says so). No soundness content: each block is guarded.

## Attacks, each with the runs that show it (v1, C23) [R]
1. **Same statement, aliases, cycles, frees.** `a1`, `a3`, `a4l`, `a4t`, `a5`, `h8`, `u1`, `u2`, `k1` (payloads), `k2` (mutual pair), `m1_atoms2`, `m2`, `m3`. A change of the link unsequenced with its read is `unsequenced_modification` in both modes (`a2_*`).
   My first `m1_atoms.c` showed a wrong function without an error (`m1c`); its helpers' contracts were themselves refused (they did not give the permission back). With correct contracts `m1c` is refused at its `check`.
2. **The measure.** No progress, swap for ever, a list that grows or keeps its length, recursion on the whole after a chain was read or written, a cycle handed on: all refused, by `termination` except the cycle (`permission`): `b1`, `b2`, `r1`, `t1`, `t2`, `b3_rec__2`. Two nodes a round, the third node, a grandchild: verified (`b1d`, `r1e`, `b3d`).
   That an `unfold`'s nested facts are true of finite instances is the advisor's reading of the plugin; I did not read its source.
3. **The guard.** Null, freed, unowned, uninitialized holder and node; an unset link beside two lists, and beside three lists and a tree; behind `&&` and `?:`: no exit 3 (`c1`, `j1`).
4. **Loops.** `d1` to `d6`, `i1`, `l1`: held and not held variables, nested loops, `do { } while (0)`, a `switch` in a `case`, `continue` and `return` out of it, first clauses, `goto`. `d2a`, `d4a`: same outcome on the base. A `switch` over a held and a not held variable: refused as on the base (`d2_two.c`, front end only).
5. **Item 11's locals, item 20, item 17.** `e1_calls__0`, `3` to `6`, `e2`, `f1`, `f2`: every lost node is a `leak`, every dangling link a `permission`; hand-overs after two and three links close all nodes.
6. **Base against v1.** Regressions: U-2 only, among the programs I ran on both. **Claim T-V reproduced in C23:** over the 1,563 test and example programs that use `CERASTES_OWNING` (no `own_via_*`), f1 and v1 emit the same Viper, or the same rejection, except exactly the four programs of T-V (`cmp.out`, no Silicon).

## Not reached
- No verdict (timeout, or stopped by me for the slots): `b3a`, `b3b`, `a4i`, `a4j`, `e1c` to `e1f` (trees). Smaller tree or list forms of each gave the expected verdict (`t1`, `t2`, `u1`, `u2`, `e2`). `b3f` was not run; its smaller form `t3a` was.
- C++20 in Silicon: four files only (`a5`, `d1`, `g2`, `x3`). T-V in C++20, the self-test cases, `test` runs of the other `own_via_*` files, and the lint: not run by me.
- Depth caps (more than 8 or 4 nodes) with chain prefixes: not run.

## What I did against the rules
- For under a minute, three verifier runs of mine were live, not two (two batches overlapped); after that a two-slot lock held it. The comparison of attack 6 ran 4 front-end jobs without Silicon. One command used a bare `&` for two batches (inside the lock).
- I stopped runs of my own (`e1_calls__2`, `a4u_trees__2`, `a4u_trees`) by process id, found by their file names under `audit-u/`; I checked for provers left behind: none. No process of mine is left; nothing was written outside `audit-u/`.
