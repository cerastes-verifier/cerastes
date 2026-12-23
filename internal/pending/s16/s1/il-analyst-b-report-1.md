# il-analyst-b report 1: table T-B (S16 session 1, lane B, phase 1)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16, S = W/build/s16/s1, P = S/il-analyst-b/p1.
[R] = read in code or output produced this session; [I] = inferred. Line numbers: `src/vir/lower.cpp` at 47dbeef2.

## Outcome

- **No stop.** At every site every value place of the other root is off where that root is null (19d's premise holds).
- **Build 19d at two sites only: 26209 (`add_place`) and 26559 (heap place).** No other site of the family exists, so
  row 3 has nothing to construct. Every other receiver disequality is row 2 (unchanged).

## Table T-B [R]

| Line | This / other root O | O null? | Tested today | Row | Built |
|---|---|---|---|---|---|
| 26209 | parameter, global or derived value place / an earlier parameter, global or derived value place of another key | yes, unless O is a global's own address | no | 1 | 19d; bare when O is global |
| 26559 | pointer local's cell place (the S11 cell place included) / any earlier non-cell value place of another root | yes, unless global | no | 1 | 19d; bare when O is global |
| 26750 | non-cell place / a local's cell (`&var`) | never | - | 2 | unchanged |
| 27365 | written atom / loop place | under `pl.gv` | yes, through it | 2 | unchanged (its lines gain the test through `gv`) |
| 27374 | written atom / earlier written `reads` atom | under `w[k].g`; `w[k].q != null` is a row (27505) | yes | 2 | unchanged |
| 27653 | two written atoms (a mapped `permission` assert, no place guard) | under `a.g && b.g`, both rows (27505, 27594) | yes | 2 | unchanged |
| 31570 | written `owns_block` cells / loop place | under `pl.gv` | yes | 2 | unchanged (same remark as 27365) |

Not receiver-receiver, not in T-B: liveness cells (26215, 26564 null-tested; 26754 O is a local; 27390, 27397 under
guards), block disequalities (28210, 28256, 28282, 31421-31453, 31581, 31736, 31927), token value (29781), hits
against arrays and ranges (28209, 28235: an array is never null; a range was closed by 19c).

**How searched:** `S/il-analyst-b/ne_sites.py` (every `BinOp::Ne` in `src/vir` whose operands are not literals; only
`lower.cpp` has any) and `noteq_sites.py` (every `not_(.. Eq ..)`: 18696 is a call's, 32603/32639 are block-level);
the guard assignments from 25000 to 33000. `loop_places` is called once (27890).

## The line that turns each root's value places off [R]

| Root | Line | Guard |
|---|---|---|
| parameter (an assigned one gets no place) | 26194, `lroot` set 26186 | `rootref != null`, rootref = the formal (`key_root_ref` 25734) |
| loaded / derived (`eb_`, `lb_`, leaf formal) | 26194 | same line, rootref = the key's snapshot variable |
| global's own place | none (26192 `if (!global)`) | never null: `loc(block, 0)` |
| pointer local, the assigned parameter copy and the entry ghost `hb_` included | 26477 `gnull`, 26537 `pl.gv = gnull` | `hb != null`; then `&& !tk` (26543) for the 19a cell place |
| local cell | none | `&var`, never null |
| owner local | not a place (holder or owner clauses); its user-invariant places carry `ov != null` (29289) | no receiver conjunct |
| liveness-only places | `value = false` (26251) | no value conjunct |

Every later write to `gv` is an `and_` (26209, 26543, 26559, 26582, 26750, 28209, 28235, 28287), and `and_` only
narrows. `lroot` is the same expression as the one in the guard, so the helper tests exactly what O's guard tests.

## Probes on `S/frozen/base` (beyond read-only T-B; one run at a time under `lane-b.slot`)

| Probe (P/) | Shape | Base result [R] |
|---|---|---|
| `g1_global_beside_null_param.c` | `int g` written beside `struct pair *o` under `o == NULL \|\| owns(*o)` | `:24 permission` writes `g`: false alarm |
| `l3_loaded_before_local.c` | loaded nullable root `h->q`, then `x = malloc` written in the loop | `:29 permission` writes `*x`: false alarm |
| `g1_new.vpr` (hand edit: `(p_o__0 != null) ==>` on both conjuncts, all lines) | | verified, 10.25 s |
| `g1_vac.vpr` (that file plus `assert false` at the end) | vacuity twin S11 did not run | the assertion is reported |

## The text of a changed conjunct (edg-backend: `recvtest_pairs.py`, the list)

- Base `(X != Y)` becomes `((O != null) ==> (X != Y))`. X = this place's receiver, Y = the other's, O = Y's root.
- Y is a plain name (`p_x__1`), or a chain `loc(member(O, k), 0)` (nested members possible [I]); O is `p_<n>__<i>`,
  `eb_<n>` / `lb_..`, `v_<n>__<i>` or `hb_v_..` [R for p_, eb_, v_ in P/*.vpr; lb_/hb_ from the code]. A global Y is
  `loc(GB_g__0(), 0)` (or a member of it): never wrapped.
- **The conjunct is not always an operand of `&&`.** A global place has no `!= null` term, so beside one other
  one-field place it is the whole guard. S11's `nulltest_pairs.py` requires `&&` (its lines 53-54): drop that.
- **Changed lines are not only `invariant` lines**: the guard is also in back-edge `assert`s (g1.vpr, assert after the
  loop) and in 27365's / 31570's lines [R g1; I the written ones]. Case splits (`==`) do not change.
- `S/tools/receiver_count.py` already counts a sole conjunct. Its "compared with null" filter is what keeps 26750's
  local cells out [I].

## The helper (phase 2), beside `apart_unless_null` (25952)

```cpp
// (S16, 19d) "`pl`'s receiver is not `o`'s", `o` a value place of another root O: `O != null ==> pl.recv != o.recv`.
// Bare where O is never null (a global's own address) or is `pl`'s own root.
E apart_receivers(const Place& pl, const Place& o)
{
    const E apart {low::bin(low::BinOp::Ne, pl.recv, o.recv)};
    const bool nullable_root {o.heap || (!o.cell && !key_is_global(o.param))};
    if (!nullable_root || same_expr(pl.lroot, o.lroot))
    {
        return apart;
    }
    return low::implies(low::bin(low::BinOp::Ne, o.lroot, low::null_()), apart);
}
```

Both sites become `pl.gv = low::and_(pl.gv, apart_receivers(pl, o));`. A heap place's `param` is negative
(`kHeapPlaceBase`), so `key_is_global` is false for it anyway.

## For test-mutator-b (which shapes show the false alarm)

- The conjunct stands only in the LATER place, toward EARLIER ones. Order: parameters by index, then globals, then
  loaded roots (a `std::set` of keys), then local cells, then pointer locals by declaration. So the nullable root must
  come first: `f(struct pair *o, int *x)`, not `(int *x, struct pair *o)`; a nullable local never blocks a parameter
  or a global; a nullable loaded root blocks only pointer locals and later loaded roots.
- A pointer local the loop does not mention is a holder, not a place: no conjunct (`v1`, `v2` verify on base).
- Do not use `l1`'s shape (`owns(*h)`, `requires` and `ensures` `h->q == NULL || owns(*h->q)`): it fails at the
  `ensures` **without any loop** (`l2_loaded_noloop.c`, `:17 permission ... returns *h->q on a path where its
  requires did not take it`). Not lane B's; not investigated. `l3` (no `ensures` on `h->q`) is the loaded-root shape.

## Verdict direction [I, with one probe pair]

The fix removes only Silicon branches in which a place was off under an unprovable guard; the "on" branch exists today
and must already verify. So no program that verifies today should fail. `v3`/`v4` (a cell the loop mentions but never
accesses, its value checked after) fail `check` on the base with `p` null and with `p` non-null alike.

No `src/` or `tests/` edit, nothing staged, no process of mine left.
