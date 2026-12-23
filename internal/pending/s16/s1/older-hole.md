# il-analyst-a3: YES, there is an older hole, on frozen/base (sha256 a81e41726c50), c23 and c++20. 2026-12-22T19:45:38Z

**Unsound on base (and unchanged on a1): a contract WITHOUT a body whose `ensures` has a value fact of `*r` after `owns(*r)`,
where a cell (`owning int *p`) can cover `*r` beside structure leaves of the result's type.** The read `*r` is routed under the
WHOLE cover but chooses among the structures' leaves only, so where `r == p` the trusted postcondition states the fact of the
LAST LEAF instead of `*r`. Probes in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/il-analyst-a3/p/`, logs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/il-analyst-a3/out/`, runner `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/il-analyst-a3/run.sh`.

| probe | shape | correct outcome | base c23 / c++20 | a1 c23 |
|---|---|---|---|---|
| h3_nobody_wrong_fact | `owning int *p, owning struct two *s`; `ensures(r, owns(*r) && *r == 5)`; caller `check(v.b == 5)` under `q == &c` | `check` error | **verified, exit 0** (both) | **verified** |
| h4_nobody_right_fact | same, caller `check(*q == 5)` (what the contract says) | verified | exit 1 `check` (false alarm) | exit 1 |
| h7_nobody_two_structs | a cell beside TWO one-leaf structures (`s`, `t`), `check(w.x == 5)` | `check` error | **verified** (c23) | **verified** |
| h1 / h5 (body, wrong: returns `p` / `&g` with `*r` != 5, last leaf == 5) | param cell / `static` cell beside `static struct two` | `postcondition` | exit 1 `postcondition` (both) | not run |
| h2 / h6 (body, correct) | same | verified | **exit 3** internal check, Silicon's own check of the postcondition (both) | not run |

So a BODY is fail closed (the return asserts read `*r` directly and Silicon also checks the routed `ensures`; a body passes only
with both), and only the trusted text of a bodiless contract is wrong. `static` cells exist only with a body on this base.

Example (h3): `int *make(owning int *p, owning struct two *s) requires(p != NULL && s != NULL) ensures(r, r != NULL && owns(*r) && *r == 5);`
then `int c = 0; struct two v = {0,0}; int *q = make(&c,&v); if (q == &c) check(v.b == 5);` verifies. An implementation
`{ *p = 5; return p; }` meets the written contract and leaves `v.b == 0`.

Fix (the one Audit A's finding 1 asks for, the record's rule): the routing's condition = the disjunction of the structure atoms'
leaf terms, each with its atom's guard. It closes h3 and h7 as well.
