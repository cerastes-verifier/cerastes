# F2/F3 roots: is one element read of the root framed today? (mutator-ts, M4.5e3 s4)

Base: `build/m4.5e3/s3/frozen/o2` (4a326cad20; S/frozen/base did not exist yet), pinned Silicon/Z3, `S/tools/memrun`, 2 runs.
Probes (C, no quantifier, one element read): `mutator-ts/probes/`, `probes2/`; outputs `mutator-ts/out/<name>.out`.
"framed" = the program verifies (and, for contracts, the same program with a wrong `ensures` gives `postcondition`: `w_*`).

## Contracts (`requires` and `ensures` of one function, both clauses read the element)
| root | atom | outcome |
|---|---|---|
| `p->a[1]` | `owns(*p)`, `reads(*p)`, `owns(p->a)`, `reads(p->a)` | framed (all four, wrong twins `postcondition`) |
| `p->t.a[1]` | `owns(*p)`, `reads(*p)`, `owns(p->t)`, `owns(p->t.a)` | framed (no wrong twin run for p->t.a) |
| `gs.a[1]` | `owns(gs)`, `reads(gs)`, `owns(gs.a)`, `reads(gs.a)` | framed (wrong twins `postcondition`; none for `reads(gs.a)`) |
| `g[1]` (F3) | `owns(g)`, `reads(g)` | framed (wrong twins `postcondition`) |
| `gv[1].x` (F3) | `owns(gv)`, `reads(gv)` | framed (wrong twins `postcondition`) |
| `p->a[1]` | sibling `owns(p->n)` only | `permission` ("the contract of `u_pa` reads `p->a[1]` without owning it") |
| `gs.a[1]` | sibling `owns(gs.n)` only | `permission` |
| `p->a[k]`, `0 <= k < 8` | `owns(*p)` | `permission` (a contract has no bound row) |

## Loop invariant and `check`
| root | what holds it | loop | check |
|---|---|---|---|
| `p->a[1]`, `p` a parameter | `owns(*p)` / `reads(*p)` / `owns(p->a)` in the contract | framed | framed |
| `p->t.a[1]` | `owns(*p)` / `reads(*p)` | framed | framed |
| `p->a[1]` with `owns(*p)` also written in the invariant | | framed | - |
| `s.a[1]`, `s.t.a[1]`, `s` a local structure | the local | framed | framed |
| `q->a[1]`, `q = p` (pointer variable) | `owns(*p)` / `reads(*p)` | framed | framed |
| `q->a[1]`, `q = &s` (local) / `q = &gs` | the local / `owns(gs)` | framed | framed |
| `gs.a[1]` | `owns(gs)` / `reads(gs)`; or `main` with no atom | framed | framed |
| `gs.a[1]`, a function that is not `main`, no atom | | `permission` ("this loop invariant reads `gs.a[1]`, which this loop does not hold") | `permission` |
| `p->a[1]`, `p` from `malloc` (a heap structure) | the block | **not framed**: `permission` ("this loop invariant reads `p->a[1]`, which this loop does not hold") | framed |
| `p->a[k]`, `0 <= k < 8` | `owns(*p)` | - | `out-of-bounds` |

So for T-A's table: every root × mode of record 0082 item 6 is framed today **but a heap structure's `p->a` in a loop invariant** (as item 6 says).

## The same roots through a quantifier or a `pure` application today (rejected at the site, front end)
- `cerastes_forall(..., p->a | p->t.a | gs.a | s.a | q->a, 4)`: `unsupported_annotation` "an argument of a quantifier of the array
  member `a` | `t.a` | `gs.a` | `s.a` | `q->a` (a member as the argument of a quantifier or a `pure` function: M4.5e1e2, decision 0063 item 1)".
- `cerastes_forall(..., g | gv, n)` in a contract: `unsupported_annotation` "an argument of a quantifier of the global array `g` in a
  contract (only a `check` or a loop invariant takes a named global array: ...)".
- `first(p->a | p->t.a, 4)` in a contract, `first(p->a | s.a, 4)` in a check/invariant: same "array member" text (`first` for "a quantifier").
- `first(g, 4)` in a contract: the "global array `g` in a contract" text.
- **`first(gs.a, 4)` has other texts** (the address-constant fold): in a `requires`: `unsupported_expression` "an array member used as a
  pointer in a contract (...)"; in a `check` (with `owns(gs)` or none): `unsupported_annotation` "a pointer argument of \"first\", which reads
  through it, that is none of: a bare pointer parameter (a contract), a pointer variable ... (M8, decisions 0062 item 4 and 0065 item 10)".
- A `pure` function cannot take a `struct P *` at all (`pure_function`), so an application never gets `gv`; only `cerastes_forall`'s `f` does.

## Found beside the probes (existing behaviour, not a new form)
A **call** in code to a function whose `requires` holds `cerastes_forall(nonneg, a, n)` already accepts `p->a`, `s.a`, `gs.a` and `g` as
the actual (`call_*`, `callw_*`): wrong values give `precondition`, the right ones verify, no atom on `gs` gives `permission`. So item 10
is about `pure` callees' quantified clauses only. A failing one over a local `s.a` took 84 s (`callw_sa`; a passing one 18 s).
