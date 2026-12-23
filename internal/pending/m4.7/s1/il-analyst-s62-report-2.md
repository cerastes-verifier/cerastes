# il-analyst-s62 report 2: S62 (c), an instance over a place (record 0076 items 13 to 16): PASSES

Outcome (plan S62 row (c)): the `nodes_filter` shape verifies, the `requires` is feasible, and every twin fails at a row that maps to a category. No variant of item 16 was needed; no stop, nothing for the owner. [R]

## Method [R]
- Source of the emitted form: `s62/c/c_plain.c` (the filter over a plain pointer returning the new head; `c_plain_seq.c` its `cerastes_seq` getter form), `c_atoms.c` (the atom `owns(*n)`, a call lending `&node->next`, the store into `*n`), `c_caller.c` (a stack predicate, `self_cell`); all by `build/cerastes verify --keep-vpr`. `c_plain` and `c_plain_seq` verify in Silicon.
- `s62/cgen.py` + `twins.py` splice the by-reference form: predicate, getter, `keep`, `free`, fold/unfold rows, atom rows are cerastes's text; hand-made are the instance rows reading the value `n.v` the cell holds, the separation row, and the leak snapshot.
- `keep` is a declared-only function; the call through the pointer inside `nodes_filter` is (a)'s subject and (d)'s combination: not spiked together.

## Results [R] (`s62/fixtures/s62_c_*.vpr`, 25 files; `s62/fixtures_c.txt` has each verdict, failing `.vpr` lines and time; the last run is of these exact files)
Positives (count getter and sequence getter each): `byref` and `byref_stack` (caller `stack_filter` passing `&s->head`): **verified**.

| Twin (count and `_seq`) | Fails at |
|---|---|
| `assert false` right after the `requires` (`false_requires`) | that assert: the `requires` is feasible |
| `assert false` under `*n == null` (`false_null`), after each recursive call (`false_call_keep`, `false_call_drop`), after `stack_filter`'s call | that assert |
| old value's instance returned (`old_value_keep`: `*n = NULL` after folding `nodes(node)`) | the held row at the return (permission) |
| `free(node)` without `*n = next` (`old_value_drop`) | the held row at the recursive call (permission) |
| a recursion that does not shorten (`no_shorten`: fold, then recurse on `n`) | Viper's termination at the call (termination) |
| a read of `*n` kept across the call (`stale_read`) | the check, one per branch (2 errors) |
| the cell inside its own node, honest C (`self_cell`: `node->next = node`, call on `&node->next`; count only) | the separation row at the call (permission) |
| the same from an impossible caller state (`self_held`: holds `node->next` and, folded, `nodes(node)`) | the separation row (permission) |

Three extra runs, not fixtures: (1) `requires nodes(*n) && owns(*n)` (order reversed): "Contract might not be well-formed" (Viper's spec check, unmapped, so `internal`): item 13's order condition must be the encoder's refusal, as written. (2) Without the separation rows the positive still verifies, `assert false` after the `requires` still fails, `self_cell` fails at the held row, but `self_held` fails **only at Viper's own precondition** (`internal`): the row is what gives that failure its category, as item 16 says. (3) An entry hint I first added in the callee (`lvloc` of pointee != `lvloc` of cell block) is not needed; the fixtures do not have it.

Times (3 runs, seconds wall, a variant with that entry hint): byref 15.5/13.3/10.5, byref seq 16.4/14.8/9.5, byref_stack 13.8/11.3/9.2, seq 14.3/12.4/9.9, false_requires 10.2/8.8/6.6, no_shorten 15.4/11.0/9.2. Final fixtures: 6.3 to 15.8 s each, two at a time, on a shared machine.

## What the lowering must emit that it does not today (Part N1)
1. `requires`/`ensures`: the atom `owns(*n)` first, then the unit over the cell's value `n.v` (`acc(P(n.v)) && (n.v != null ==> acc(lvloc(block_of(n.v)).lv, write))` for a nullable predicate). In the `ensures` it is the value at return.
2. At each call with the argument `m` (`n` or `&v->m`): the atom rows (as today; liveness lent = half of `perm(lvloc(block_of(m)).lv)`), then the **separation row** `m.v != null ==> lvloc(block_of(m.v)) != lvloc(block_of(m))` (permission), then over `m.v`: shape/`WF`, held, liveness `== write` and `> none` under the guard; no non-null row when nullable. This order matters (the cell's permission is shown before `*n` is read).
3. At each return: the atom rows, the separation row, the instance rows over `n.v`, the getter `ensures`; the leak exemption as a snapshot `ex := n.v` taken there (`forperm x :: x == ex`).
4. Getter in `ensures` and measure: `(n.v == n.v) ? g(n.v) : 0` (sequence: `sq_len(... : sq_empty())`); the old value is `old(<the whole expression, the read of n.v included>)`; `decreases` is the same expression on the current value.
5. `__wf` needed nothing new in the spike (the method's own specification is framed by the clause order); not tested: a `__wf` that must check an expression over `*n`.

## Not exercised (for audit N)
Two instances in one contract (`nodes(*n) && nodes(m)`, the strict pair row with a loaded pointer), two parameters with `*n == *m`, a predicate loop beside `owns(*n)`, `&x` (S62 (e)), the lint's predicate rules.

No file of `src/`, `tests/`, `scripts/` touched; no `run_tests.py`; all my runs under `timeout`, in the foreground; no java/z3 of mine left (the three alive at the end have their cwd in another session's scratchpad and in `s1/base-wt`); `s62/logs/tmp.*` removed.
