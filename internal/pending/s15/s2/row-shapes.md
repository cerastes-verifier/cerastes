# Row shapes of record 0078 item 6 (il-analyst-p, 2026-12-26)

## Outcome
No `inhale`, no axiom, no new trusted row, no Silicon option. Recommended: form (b), one clause per permission, flag and value per leaf (the order `read_only_group_rows` prints for an array), one liveness row per BLOCK, last. Form (a) costs the same. Over 60 s: see "Times" (three const structures in one function, under machine load).
How far these are the encoder's texts: hand-modelled (`il-analyst-p/gen.py`) on the pin's own Viper for `const int K[1]` (`il-analyst-p/vpr/a1.vpr`) and for a mutable structure global (`vpr/st_mut.vpr`). The holder, loop, call and return rows are copied from that shape; `f_rd__0` and the body reads are cut down (no `goto l_end`, no `__wf` methods). The real lowering's text will differ in those parts.

## Scalar (Part G1): block `GB_k__N`, one cell, value v

program_start `ensures` / a holder's `requires` (the pure row first, once):

    (len(GB_k__0()) == 1) && (lvloc(GB_k__0()) == loc(GB_k__0(), (-2)))
    acc(loc(GB_k__0(), 0).v_int, write / 2)
    acc(loc(GB_k__0(), 0).d_int, write / 2)
    loc(GB_k__0(), 0).d_int
    loc(GB_k__0(), 0).v_int == 7
    acc(lvloc(GB_k__0()).lv, write / 2)

A holder's `ensures` and a loop's `invariant`s: the last five. Before a call of a holder and at a `return`:

    assert acc(loc(GB_k__0(), 0).v_int, write / 2)
    assert acc(loc(GB_k__0(), 0).d_int, write / 2)
    assert perm(lvloc(GB_k__0()).lv) >= (write / 2)

A read of `k`: `assert perm(loc(GB_k__0(), 0).v_int) > none`, `assert loc(GB_k__0(), 0).d_int`; no bounds row. `&k` is `loc(GB_k__0(), 0)`, lent to `reads` as any cell.
A function pointer is the same with its own cell type (not timed: no separate run).

## Structure (Part G2)

Pure row (program_start and a holder's `requires`; not repeated in `ensures` or invariants, and every program here verifies so): `len(B) == 1`, `lvloc(B) == loc(B, (-2))`, `len(member(..)) == n` per leaf and nested member, and the nested distinctness `loc(B, 0) != loc(member(loc(B, 0), 2), 0)`, as the mutable twin's program_start states them.
Then per leaf in member order. A scalar leaf `L = loc(member(loc(B, 0), k), 0)`:

    acc(L.v_int, write / 2)
    acc(L.d_int, write / 2)
    L.d_int
    L.v_int == 1

An array leaf `M = member(loc(B, 0), 3)` of 8:

    forall k: Int :: { loc(M, k) } ((0 <= k) && (k < 8)) ==> acc(loc(M, k).v_int, write / 2)
    forall k: Int :: { loc(M, k) } ((0 <= k) && (k < 8)) ==> acc(loc(M, k).d_int, write / 2)
    forall k: Int :: { loc(M, k) } ((0 <= k) && (k < 8)) ==> loc(M, k).d_int
    loc(M, 0).v_int == 10          (one row per element, through 7)

Last, once per block: `acc(lvloc(B).lv, write / 2)`.
At a `return` and before a holder's call: for EVERY leaf its two `acc` rows as `assert`, then `assert perm(lvloc(B).lv) >= (write / 2)`.
Full program texts: `il-analyst-p/out/{scalar,struct}{1,2,3}-{split,conj}.vpr`, `flat*` (no array members), `sl-struct1.vpr` (main names nothing, holds the callee's group: the static-local case; the pin does this today for a `static const` array, `vpr/sl_arr.vpr`, the `invariant`s and marked rows in `f_main`).

## Times
Silicon alone on this workstation (jar of the worktree, `--numberOfParallelVerifiers 1`, `memrun`, `timeout 180`), 2 at once, wall seconds, JVM start included. Each cell: median of three (min-max). Other sessions loaded the machine (load average 20-40 in the later rounds), so the spread is wide; the first round (nearly idle) is the minimum in most rows.

| objects in one function (holder + main with a loop, two outer calls) | 1 | 2 | 3 |
|---|---|---|---|
| const scalar, (b) split | 4.5 (3.1-9.7) | 6.0 (3.5-8.9) | 8.3 (5.1-12.3) |
| const scalar, (a) conjunction | 4.8 (3.1-9.5) | 6.5 (3.6-8.7) | 8.1 (5.1-12.0) |
| mutable scalar twin (encoder's own) | 3.5 (3.4-12.8) | 5.2 (4.7-20.6) | 7.3 (6.6-17.4) |
| const struct, (b) split | 10.9 (6.6-20.2) | 21.0 (17.3-23.9) | **88.4** (53.0-98.8) |
| const struct, (a) conjunction | 10.6 (6.6-18.2) | 20.8 (19.9-24.3) | **71.1** (52.7-96.8) |
| mutable struct twin (encoder's own, `cerastes_reads(k)`) | 56.7 (53.1-60.5) | **> 180** (one run, timeout) | **> 180** (one run, timeout) |
| const struct without the two array members (b) | 6.0 (3.2-6.3) | 7.6 (4.5-9.3) | 10.6 (6.2-13.7) |
| today's const arrays alone: n x (`int[8]` + `char[8]`) | 9.1 (4.7-13.1) | 13.6 (8.5-20.0) | 25.7 (15.5-31.3) |
| const struct, static-local shape (main names nothing) | 8.4 (5.1-9.3) | | |
| mutable static struct local twin (`tw/sl_mut2.c`) | 9.9 (9.9-10.3) | | |

Mutable twins state what a contract can: the scalar members' values; no array element (a contract cannot read an array member of a global: "a place of a contract this version cannot read"), so their text claims LESS than the const one.
Over 60 s: three const structures, each with `int[8]` and `char[8]`, in one function (53 s nearly idle, 71-99 s loaded). The cost is the array leaves (without them 6-14 s). It is far below today's mutable structure of the same type.
Cost attribution at two structures, one run each, NOT candidates: array-leaf permissions per element instead of quantified: 145.9 s (keep the quantifiers). Element values dropped: 10.3 s, and the program no longer verifies (`res == 264`).

## Wrong variants of form (b) (one run each; every one failed, one error, at the row named)
`il-analyst-p/out/w-{scalar,struct}-*.vpr`, `rw.txt`; scalar with two objects, struct with one.

| variant | row that fails |
|---|---|
| store through `(int *)&K` (`v_p.v_int := 5`) | the assignment: insufficient permission to `v_p.v_int` (scalar, struct) |
| store into a member / array element through a pointer (struct) | the assignment: insufficient permission |
| callee keeps `write / 4` of a cell, then `main` calls the holder | `assert acc(L.v_int, write / 2)` before the call |
| the holder itself loses the share before it returns | the same row at the `return` |
| claimed wrong value (scalar; scalar member; array element) | that `assert ... == ...` |
| `assert false` at the end of `main` | `assert false` |

The store variants fail at Viper's own assignment; the encoder's permission row in front of a store (existing, unchanged) is not in these hand texts.

## The liveness row, doubled (`lv-*.vpr`): the lint must pin exactly one per block
- Two liveness rows `write / 2` (sum `write`): the correct program **verifies**, and `assert false` still fails. No verdict shows the fault.
- Three (sum 3/2 `write`; what "one per leaf" gives for any structure with three or more leaves): `assert false` at the end of `main` **verifies** (`lv-scalar1-n3.vpr`, `lv-struct1-n3.vpr`): program_start's `ensures` and the holders' `requires` are inconsistent, everything is vacuous, and no row of Silicon's says so.
So: one liveness term per block is a soundness condition, checked by the lint (`ROBlock`: exactly one `lv` row per block in every group), with an `assert false` must-fail twin over a structure of at least three leaves as the test.
