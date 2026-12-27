# Part A's row shapes and times (il-analyst-p, S15 session 3, 2026-12-27)

[R] = read or run this session; [I] = inferred. Paths below are under `S=build/s15/s3`. Generators: `il-analyst-p/gen.py` (global groups), `fz.py` (freeze), `wrong.py`, `lwrong.py`.

## Outcome
No `inhale`, no axiom, no trusted row, no Silicon option. The global groups are today's builders at `write / 2` (liveness once per block, last). The freeze of a matrix or of an array of structures NEEDS A METHOD OF A NEW SHAPE (proved, with a body): **this amends record item 2** and is the orchestrator's to decide with counsel before code. `bool`, enumeration and pointer arrays need no new shape (`fz_arr_T`).
Arrays of structures are slow: two or more objects with a nested struct and an `int[4]` per element are over 60 s (110 s; three > 180 s). The mutable twins of the same types are slower still, so no shape is "too slow to build"; tests must be small.

## How far these are the encoder's texts
Global groups: hand-modelled on the pin's Viper for a `const int` array holder (`vpr/k.vpr`, `vpr/kl.vpr`), with facts rows, value rows, leaf order and reading rows copied from the pin's mutable twins (`vpr/tw_{a..e}.vpr`, `vpr/al.vpr`). The holder's and `main`'s bodies are cut down (no `goto l_end`; callee ensures read the member directly, not the encoder's conditional). Locals: the pin's own Viper of the mutable twin (`vpr/l-*.vpr`) with the freeze inserted and every later row at `write / 2` by script. Nothing here was run through the real lowering (it does not exist).

## Texts
### Group of a `const` array of static storage (share `write / 2`)
Pure rows (program_start `ensures` and a holder's `requires`; not in `ensures` or invariants): `len(B) == N && lvloc(B) == loc(B, (-2))`, and per array of struct / matrix one quantified facts row `forall k {loc(B, k)} 0<=k<N ==> len(member(loc(B,k), m)) == .. [&& loc(B,k) != loc(member(loc(B,k), 2), 0) for a nested struct]`, as the mutable twin's program_start states them.
- `bool`, enum, pointer, function pointer: the integer array's text with the cell type (`v_bool`, `v_enum_..`, `v_ptr_int`); a pointer value is `null` or `loc(GB_g, 0)`.
- Matrix: `array_start_rows`' matrix text (`matrix_start_rows`): two-binder `forall k, j {loc(member(loc(B,k),0),j)}` for `acc v`, `acc d`, `d`; listed cells `== v`; per listed row a `forall j` zero rest; one `forall k, j` over unlisted rows.
- Array of structures: `agg_array_start_rows`' text: per leaf the three quantified rows (array leaf: two binders), then per element and leaf `loc(member(loc(B,i),m),0).v == v` (array leaf: per listed cell, then `forall j` zero), then per leaf one `forall k` over the unlisted elements.
- `const` structure with an array of structures or a matrix member: the same builder over `blk = member(loc(B,0), m)`, without liveness; its scalar leaves as `read_only_struct_group` prints them.
- Last: ONE `acc(lvloc(B).lv, write / 2)` per block.
- At a `return` and before a holder's call: per leaf the two quantified `assert .. acc(.., write / 2)` rows, then `assert perm(lvloc(B).lv) >= (write / 2)`.

VALUES: keep the encoder's rows (one per element and leaf, quantified zero rest). One quantified row for a leaf whose values are all equal is 2-4x faster for large elements but real tables have distinct values. A third form (one quantified row per leaf whose value is a nested `(k == i) ? v : ..`) is faster only for large elements (table); not recommended (new lint shape, slower for small ones). One conjunction per element is slower (129 s against 110 s).

### Freeze (locals): proposed text F3, one proved method per element type
    method fz_sarr_<tag>(r: Ref, n: Int)          // <tag>: the element struct or row type, as alloc_arr_<tag>
      // per element leaf in elem_leaves_ext order, L(k) = loc(member(loc(block_of(r), k), m), 0); nested: one more member step; array leaf: loc(member(.., m), j) with two binders
      requires forall k: Int :: { L(k) } ((0 <= k) && (k < n)) ==> acc(L(k).v_T)
      requires ... acc(L(k).d_T)
      ensures  ... acc(L(k).v_T, write / 2)   and   acc(L(k).d_T, write / 2)
      ensures  ... (L(k).v_T == old(L(k).v_T))   and   (L(k).d_T == old(L(k).d_T))
      decreases
    { }
Call: the leaves' marked `internal` rows held whole, then ONE `fz_sarr_<tag>(first slot, N)`; a structure local binds each array member's first slot to `fz__n` first (existing mechanism).
From the freeze on: every `acc` of the array's leaves at `write / 2` (loop places, exits), and at each exit **one share row PER LEAF**, `assert perm(L(0).v_T) == write / 2`, not one per array (a freeze that misses a leaf is otherwise unseen).
The other form, F1 (methods `fz_mem<d>_<t>(r, n, m..)` per leaf path, one call per leaf), costs the same; F3 is recommended: one call per array, and a missing leaf is a missing line of one method [I]. The direct quantified `exhale` (F2) is not an option: timeouts.
Full texts: `il-analyst-p/loc/<kind>-<n>-{mut,F1,F2,F3}.vpr`, `lw/ok-{S1,M}.vpr`.

## Times
Kinds: I `int[8]` (baseline); B `bool[8]`; E `enum[8]`; Q `int*[3]`; SS `char[3][8]`; M `int[3][4]`; S1 `struct{x,y}[4]`; S2 `struct{x,y,struct{lo,hi},int a[4]}[4]`; R1 `struct{n, struct{u,v} es[3]}`; R2 `struct{n, int m[2][3]}`. Each holder has a loop with a variable index; `main` calls it twice. Wall seconds, JVM start included, `memrun`, one Silicon verifier, 2 or 3 runs at once. **One run each, not medians** (second runs under another load are not comparable). Cells: 1 / 2 / 3 objects in one function.

### Global groups (load average 15-20)
| kind | per-element values (encoder's form) | equal values, one row | conditional row | `reads_range` lend (1 / 2) |
|---|---|---|---|---|
| I | 4.0 / 5.0 / 6.2 | | | 4.7 / 6.1 |
| B | 4.1 / 5.0 / 6.2 | 4.0 / 4.7 / 5.5 | | 4.4 / 6.0 |
| E | 4.0 / 4.9 / 6.2 | | | 4.3 / 6.3 |
| Q | 4.0 / 5.1 / 7.3 | | | 4.5 / 6.9 |
| SS | 4.4 / 5.0 / 7.2 | | | 4.8 / 5.3 |
| M | 4.5 / 6.3 / 11.2 | 4.4 / 5.3 / 7.0 | - / - / 16.8 | 5.3 / 9.5 |
| R2 | 5.1 / 6.6 / 14.0 | | | 6.0 / 11.4 |
| S1 | 5.1 / 10.1 / 18.7 | 6.1 / 8.0 / 10.3 | - / - / 22.0 | 8.1 / 17.4 |
| R1 | 6.0 / 11.6 / 22.9 | 6.1 / 9.8 / 12.9 | - / - / 24.2 | 7.7 / 18.8 |
| S2 | 17.8 / **110.6** / **> 180** | 9.7 / 25.7 / 49.0 | - / 32.3 / **77.8** | 37.7 / not run |
Second run of S1 per element at load 65-75: 10.6 / 16.7 / 29.7.
S2-2 with the value rows removed (no candidate; it no longer verifies): 72.5 s.

### Mutable twins of the global kinds (a contract cannot `reads_range` a global: refused; so a callee with pointer parameters that `main` calls twice, the pin's own text, load 65-75)
B 10.2 / 18.2 / 45.4; M 11.9 / 20.7 / **> 180**; S1 17.6 / **102.2** / **> 180**; S2 **130.4** / not run.

### Frozen locals (load 40-75, inflated; compare within a row; two exits, one loop; 1 / 2 / 3)
| kind | mutable twin | F1 (per leaf; for B, Q: `fz_arr_T`) | F3 (per element type) | F2 (`exhale`) |
|---|---|---|---|---|
| B | 7.1 / 12.5 / 22.5 | 7.8 / 12.4 / 24.7 | | 8.2 / 19.7 / 53.2 |
| Q | 8.7 / 11.5 / - | 10.6 / 13.7 / 25.5 | | 11.6 / 14.1 / - |
| M | 7.5 / 28.3 / **> 180** | 7.4 / 21.7 / **89.2** | 6.9 / 23.6 / **131.7** | 10.6 / **> 180** / **> 180** |
| S1 | 15.8 / **145.9** / - | 13.4 / **103.9** / - | 13.8 / **104.9** / - | - / **> 180** / - |
| R1 | 12.8 / - / - | 16.7 / **69.6** / - | - / **70.3** / - | |
| R2 | - / 37.6 / - | - / 32.5 / - | - / 34.0 / - | |
| S2 (4 elements) | 1: **> 500** | 1: **> 180** | 1: **> 500** | 1: **> 180** |
| S2 with 2 elements | 1: **270** | | 1: **184** | |
The frozen forms F1/F3 cost no more than the mutable twin. S2's nested and array leaf shapes of F3 are shown to verify only by the 2-element run; a 4-element local of S2 did not finish in 500 s, mutable or frozen (UNCLEAR whether it verifies at all).

## Wrong variants (each one run, one failing row unless said)
Global groups (`wr/*.vpr`, `round-wr*.txt`, `round-ewr.txt`):
| variant | row that fails |
|---|---|
| store through a pointer into `T[1].x`, into a matrix row, into `es[2].v` | the assignment: insufficient permission |
| callee keeps half of one element's leaf inside the holder | the holder's loop invariant `acc(.., write / 2)` |
| `main` lends to the keeping callee, then calls the holder | precondition of `f_h` |
| claimed wrong value: a middle element, the LAST element's last leaf, a zero-filled element (S1, S2, R1, M) | that `assert`; the right zero verifies |
| `assert false` at the end of `main` (S1, M, R1, Q with 1, 2, 3; S2 with 1) and of a holder (two objects: S1, S2, M, R1, Q) | `assert false` |
Per-element rows: last value and `assert false` repeated on S1, S2, R1, M (one object): the same. The other variants ran on the conditional-row form (same permissions, same facts).
Locals (F3, S1 and M, one object; `lw/*.vpr`):
| variant | result |
|---|---|
| store through a pointer after the freeze | insufficient permission |
| the freeze call dropped | the share row (2 errors) |
| one leaf's call dropped (F1) | THAT leaf's share row |
| `assert false` at the end; wrong value | fail |
| the freeze with `N - 1` | **VERIFIES** |
The last is the lint's: the call's `N` against the allocation's, as for `fz_arr_T` today; and for F3 the method's leaf list against the element type's.
Injectivity: the mutable twin states only the member lengths and, for a nested struct, `loc(B,k) != loc(member(loc(B,k),2),0)`; distinct elements come from the domain's `loc_inv`/`member_inv` [R `vpr/tw_a.vpr`]. No group was vacuous.

## Recommendation
- Build all of Part A's shapes. `bool`, enum, pointer, char rows, matrices: fast as globals; no special limit.
- Arrays of structures: build with the encoder's per-element value rows; list the cost as a limit (M8); tests with at most ONE object of a nested-or-array-member element, or two of a two-scalar element (globals; as locals one).
- A local array of structures with a nested struct and an array member is very slow already today (the mutable twin, 270 s for two elements, loaded): no test of its `const` form in the normal tier.
- Freeze of a matrix or struct array: F3 (record item 2 amended). Three frozen matrices (90-130 s) or two frozen struct arrays (70-105 s) in one function are over 60 s loaded, as the mutable twins are.
- Lend of a whole array of structures is exponential in the leaf count (question 1528's `min` expression, `vpr/al.vpr`): tests lend elements of at most four leaves.
- Not to build: the quantified `exhale` freeze; one value conjunction per element; the conditional value row (keep in reserve if the orchestrator wants S2-sized tables fast: 3x on two objects).
