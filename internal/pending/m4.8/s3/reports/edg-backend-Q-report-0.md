# edg-backend-Q report 0: the dead-pointer hole through a member array (measured)

VERDICT: the hole is real in the new positions of a loop invariant (`||`, `?:`) and left of `||` in an `ensures`; the base has the same
hole in its older positions. The widening (S/q/widen.diff, NOT in the tree) closes it and refuses no test or example beyond what item 1 refuses.
SEPARATE STOP, please decide: item 1 itself flips two tests S19 wrote (below).

## STOP: item 1 (2243 (c) as answered) refuses two existing tests of R/s19
- tests/memory/forall_strlen_argument_or.c (`// expect: verified`, c23, c++20) and its twin tests/memory/negative/forall_strlen_argument_or_false.c
  (`// expect: error precondition @ L30`): `cerastes_strlen(s)` as an argument left of `||` in a requires and right of `||` in a loop invariant.
  New with S19 Part B (1965ce83ee); neither verified on 6a648313a2. They are exactly the form the owner refused. I edit no expect line (invariant 1).
  Nothing else in the tree changes. Options: (a) both become rejections (`unsupported_annotation`; the requires' refusal brings a second, cascaded
  `cerastes-string` diagnostic on L21); (b) rewrite the programs into accepted positions (plain conjuncts) and pin the refusal separately (the
  new tests of test-mutator-1 may do that already); (c) the owner's answer is narrowed. I would do (a) or (b).

## 1. Member arrays reached through a pointer, over zero elements, pointer dead
Programs S/q/dm/<variant>-<position>.c; std c23. base = s1/frozen/base, tip = frozen/s19tip, new = my item-1 build (Viper of tip and new identical).
Smallest wrong program: S/q/dm/arrow-N1inv.c (`{ struct S b = {0}; lp = &b; }` then invariant `c > 0 || cerastes_forall(nn, lp->arr, 0)`).

| position | lp->arr, (*lp).arr | lp->in.arr |
|---|---|---|
| new: inv `g \|\| forall` | base refused (position); tip, new VERIFIED | same |
| new: inv `g ? true : forall` (arrow only) | new VERIFIED | not run |
| new: check `g \|\| forall`, `g ? true : forall` | tip, new: `lifetime` (caught) | same |
| new: ensures `forall \|\| g` (param, freed) | base refused; tip, new VERIFIED | not reachable (no heap storage of such a struct) |
| new: do-once invariant | refused at tip and new (member argument not taken there) | same |
| older: inv conjunct | base, new VERIFIED | same |
| older: plain check | base, new: `lifetime` | same |
| older: plain ensures (param, freed) | base, new VERIFIED | not reachable |

- `v[0].arr` (dead v), `pp[0]->arr`, `(*pp)->arr`: refused in every position on base, tip, new (not a member-argument form).
- a row of a member matrix `lp->m[1]`: refused everywhere (older positions: "element of a pointer argument ... not a pointer variable"; new
  build, new positions: my `p + c` text).
- `*m`/`m[0]` of a row parameter: refused. `st.p`, `v[0]` (pointer read from memory): refused (older rule).

## 2. The widening (S/q/widen.diff; built out of tree as S/q/widen/cerastes; the tree does not have it)
In an opened position refuse a pointer argument that is a member-array address whose chain ends in a pointer value (not `AddrOf`/`GlobalAddr` of a
named object). encode.cpp + check.cpp, about 40 lines; no self-test cases yet.
- arrow/star/nested in the new positions: refused. `s.arr` of a named local: accepted. A live `lp->arr` in a new position: now refused (right
  program; none verified on the base). Older positions unchanged.
- A global's member `g.v[1].arr` in an invariant is refused already at the tip (older rule), so nothing to keep there.
- Way out, tried: `const int *q = lp->arr;` before the clause VERIFIES (S/q/wd/way_local.c); with a dead lp that line is `lifetime`
  (way_dead.c). In a contract: `g \|\| cerastes_forall(...)` (older position).
- Tests and examples of R/s19 it would refuse: NONE beyond item 1's two strlen tests (regen over 763 files with `cerastes_forall` + tests/vlibc:
  3008 .vpr/.map files byte-identical to item 1's build; 607 rejection runs: same texts).
- Not covered by it: the older positions (base has the hole: S23, 2235 (b)); a plain dead `p` over zero elements (2239: accepted).

## Item 1's proof (without the widening), done
regen over the same set: tip vs new 3008 files, 0 differ, 4 programs missing (the two strlen tests, both modes); 607 rejection runs: 0 differ.
