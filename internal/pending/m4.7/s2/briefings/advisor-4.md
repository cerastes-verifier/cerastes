# Advisor call 4 (M4.7 session 2): Audit X's findings, and a narrower rule for covers by a `static` local

Session: M4.7 session 2, hour 4.0, no compaction; Commit 1 landed (bd865404). Kind of call: questions that block Commit 2 (Part X).
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2. Record: $W/internal/decisions/
0076-function-pointers.md item 8 (amended in the tree for Part X). Audit X: $S/auditor-report-3.md (programs in
$S/audit-x/p/). Your report 2 is the rule Part X was built on. Report: $S/advisor-report-4.md as well as handing it back.

## Facts
- **W1, a wrong program verifies (Commit 1 and the base's shape too; not a regression).** `where()` hands out `&s` (`static struct
  outer`) under `owns(*r)`; a declared-only `struct buf* get(void) ensures owns(*r)`; the other unit's `get` returns
  `&where()->in` and verifies; `a = get(); a->n = 1; where()->in.n = 2; check(a->n == 1)` verifies here. The cover is by the
  local's own type or a scalar non-array leaf (`static_can_cover`, `src/vir/vir.cpp`; `cov_of`, `src/vir/lower.cpp` about
  12576); a nested structure and an element of an array member are neither.
- **The part rejects correct programs that verify today, more than 717's price told the owner:**
  (2) `static struct state st; init_state(&st);` in an exported function, `init_state` only declared, `owns(*p)`: `permission:
  passes st twice` (`p/e10_…`); (3) exit 3 for a declared-only `int* get(void) ensures owns(*r)` beside two exported functions with
  a `static int` each (`p/f02_…`; the same defect is older for a function with a body); (5) `p = get(); put(p);` is an error
  whenever ANY escaped function has a `static` of the pointee type, for `int` any `static int` counter (`p/e03_…`, `p/e11_…`);
  (6) refusal (A) rejects a local because of an unrelated constructor of its type (`p/e05_…`); (4) no verdict in 300 s for a
  correct program with two owning `static` locals (`p/i01_…`).

## Q1. Which `static` locals can cover the output of a function without a body? (soundness; blocks)
**Proposed rule.** A `static` local `s` is **handed out** when a function `f` **with a verified body** carries `s`'s implicit atom and
has an output `owns` atom that `s`'s atom can cover (the lowering's `cov_of`, which already decides exactly this for `f`).
Then, for every method without a body (declared-only, `fnptr_ext_<k>`):
  1. its output atoms are covered by the **handed-out** `static` locals only (today: by every carried one of the type);
  2. refusal (A) (brings a block and can cover): only for a handed-out `s`; refusal (B): only for a handed-out `s`;
  3. **W1:** when a handed-out `s` has a proper part (nested structure, element of an array member, at any depth) of the pointee
     type of an output atom of a method without a body that carries `s`'s atom, and the lowering cannot cover it, `s` is
     refused at its declaration like (A) and (B).
*Argument for 1.* A foreign function returns `owns(*r)` with `r` inside `s` only if its unit holds a permission on `s`. The
permission on `s` never leaves this unit except (i) through an output atom of a function with a body that covers it
(that is "handed out"), or (ii) as an argument under an atom of a declared-only function, `init(&s)`, which draws the
"passes `s` twice" error, since the callee carries `s`'s atom too. If neither, the foreign function's own proof of `owns(*r)`
excludes `r == &s`, so giving the caller `owns(*r)` unconditionally is right, and the caller may conclude `r != &s`.
*Effect.* (3), (5) and (6) go away for a `static` local nobody hands out (counters, buffers), and 725's refusal is what the owner was
first told ("whose address a contract hands out"), up to types.
*What I am unsure of:* a function with a body that gets the atom only because it calls a declared-only function (all escaped
locals) and whose output has the type: `s` counts as handed out though it is not: conservative, accepted. Whether `s` can be
handed out by a **parameter** output (`owns(**pp)` with `*pp = &s`), by a member of a returned structure, by an owning global
or by a function pointer's result: `cov_of` decides covers for every output atom site, so `handed out` follows it, if it does.
Options: (a) the rule; (b) keep x1's rule and add W1's refusal only: sound as (a), rejects many correct programs and gives exit 3
on ordinary ones; (c) no cover for declared-only outputs at all: W1's whole class verifies.
**Recommended: (a)**, with a second Audit X round scoped to it (30 minutes).

## Q2. `init_state(&st)` (finding 2): keep the error, or let the explicit atom stand for the implicit one? (soundness)
- Keeping it is fail closed and, I think, needed: the other unit may write `*p`, call this unit's exported function (whose contract
  cannot say that it uses `st`), and promise `p->n == 0`; both units verify, and the promise is false. Accepting the call
  without forgetting what the callee promises of `*p` would leave exactly 717's hole.
- So: keep the error; its message names the `static` local, the callback and the way out (`st` at file scope); record 0076's
  Consequences state it; a must-fail test and the way out as its twin. **The owner was not told of this price** when he answered 717 (a)
  (he was told of lost values and of `unsequenced`). I would tell him now, in the session, with the option of accepting the
  idiom as a stated limit; no default is needed, since the fail-closed form is what his answer built.
**Recommended: that.**

## Q3. Findings 3 and 4 (exit 3 with two handed-out locals; no verdict in 300 s)
- After Q1 (a), finding 3 needs two handed-out locals of one type; for functions with a body it is older than the row
  (`p/f01_…` on Commit 1). Finding 4 is the solver's cost of two owned blocks over calls of declared-only functions (the base with the
  same atoms written by hand is as slow: $S/test-mutator-c-report-2.md, point 3).
- **Recommended:** both stated (record 0076 Consequences; notes for M4.8, whose subject is owners in loops and arrays), 3 with a pin
  if the harness can state exit 3 (it cannot, I think: then a probe in `internal/pending`), neither blocks Commit 2.
