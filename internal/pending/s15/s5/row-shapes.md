# S15 session 5, Part M: rows by hand (il-analyst-l), 2026-12-28

Method [R]: non-`const` twin programs (`il-analyst-l/probes/*.c`) lowered by the build of `build/cerastes` as of 02:08 local (
a copy taken into `il-analyst-l/`, removed after the runs) with `--cerastes_verify_selftest=silicon_timeout`; the `.vpr` edited by `il-analyst-l/hand/{a,b,c,d,e}.py`
to Part M's shape; Silicon through `il-analyst-l/vrun.sh` (memrun), at most 3 at a time. Machine load 6 to 18 java, so times compare
only roughly. Texts and outputs: `il-analyst-l/hand/*.vpr` and `*.vpr.out`. Times are wall seconds for the whole file.

Shape used for a `const` leaf `L` (member `id`):
    assert !((perm(L.v_int) != write) || (perm(L.d_int) != write))             // internal, after the last initializer store
    exhale acc(L.v_int, write / 2) && acc(L.d_int, write / 2)
exit: `!= write / 2` rows and `exhale acc(.., write / 2)`; contract clauses `acc(L.., write / 2)` under `owns`;
caller rows `perm(L..) >= write / 2`; callee return rows `== write / 2`.

## (a) `struct item { const int id; int count; } s = {1, 2};` (a_local)
| text | result | s |
|---|---|---|
| base a_local | verified | 14.9 |
| a_ok | verified | 22.2 |
| a_w_store (store through the address of `id` after the freeze) | 1 error, the store's row `!= write` (@61) | 24.0 |
| a_w_exitwrite (exits keep `write` for `id`) | 1 error, the exit row `!= write` (@66) | 16.5 |
| a_w_wrongleaf (the half stated for `count`, `write` for `id`) | 1 error, the `id` exit row (@66) | 31.2 |
| a_w_nofreeze (freeze dropped) | 1 error, the exit row `!= write / 2` (@64) | 15.9 |
| a_silent_nofreeze_noshare (both dropped) | **verified**: only the lint or a store twin sees it | 21.0 |
| a_vac (`assert false` before the exit) | 1 error, `false` | 20.1 |

## (b) `bump(p) requires(owns(*p))` on a local and a `malloc`ed item that is then freed (b_bump)
| text | result | s |
|---|---|---|
| base b_bump | verified | 28.0 |
| b_ok (clauses at the half, caller rows `>=`, local frozen, `free` rows unchanged at `write`) | verified | 26.8 |
| b_w_calleestore (callee writes `id` through a cast) | 1 error, the store's row | 23.9 |
| b_w_callerrows_write (caller rows left at `== write`) | 1 error on the local's call (fail closed) | 23.5 |
| b_w_heaprows_eqhalf (heap caller rows `== write / 2`) | 1 error: **caller rows must be `>=`**, the heap caller holds `write` | 19.2 |
| b_vac_local, b_vac_heap | 1 error each, `false` | 31.4, 29.6 |
The heap caller keeps the other half of `id` across the call, gets the half back, and `free`'s `!= write` rows pass. The local's caller
gives its WHOLE half: it keeps the value only because `bump`'s `ensures` says `p->id == cerastes_old(p->id)`.
`owns(*p) && owns_block(p)` in one list is refused today [R: error #cerastes-unsupported_annotation, record 0047 item 4], so
`owns_block` alone carries a block that is freed, at `write` on every leaf: no `destroy` loses anything.

### The sums: `f(p, q) requires(owns(*p) && owns(*q))` (b_two, `struct pos {x, y}`)
| text | result | s |
|---|---|---|
| base b_two | 2 errors, the call rows `p != q` (`f(p,p)` heap, `f(&s,&s)`) | 32.4 |
| c_oneconst (`x` const) | the same 2 errors | 28.0 |
| c_oneconst_norows (call rows deleted) | both calls fail at f's precondition: `y` on the heap, `x` on the local | 28.4 |
| c_allconst (both members const) | **3 errors: also f's OWN row `p_p != p_q`, map tag `internal`, "two places the contract of `f` owns are different"**: a correct `f` rejected | 39.7 |
| c_allconst_norows | f's internal row; the local call fails at the precondition; **the heap call `f(p,p)` passes the precondition** (half + half = write) | 37.8 |
| c_allconst_fact (`requires p != q` added to f, internal row kept) | f verifies; only the two call rows fail, as today | 30.4 |
So over a type whose every leaf is `const`, permissions no longer give `p != q`. The call rows stay the net. The internal row must be left
out (or `p != q` stated) for such a pair: `lower.cpp` 28320-28327.

## (c) arrays, array members, nesting, parameter copy, copy from `*p` (c_arr)
| text | result | s |
|---|---|---|
| base c_arr (5 functions) | verified | 68.6 |
| d_all: `struct item a[2]` frozen by a NEW method `fz_carr_item` (quantified, the `id` leaf only, with a body); `const int tag[4]` member by the existing `fz_arr_int` over its first slot; by-value parameter copy; `struct item t = *p` | verified | 58.7 |
| d_arr_w_store | 1 error, the store row | 35.7 |
| d_arr_w_short (`fz_carr_item(a, 1)`) | 1 error, the exit's all-cells row `perm(..) == write / 2` | 41.1 |
| d_arr_w_nofreeze | 1 error, the same row | 35.4 |
| d_tags_w_store (store into `tag[2]`) | 1 error, the store row | 37.2 |
| d_nested (`struct outer { struct item in; int m; }`) | verified | 36.5 |
| d_nested_w_store | 1 error, the store row | 35.0 |
| d_all_vac, d_nested_vac | 5 errors `false` each, one per method | 58.9, 57.0 |

## (d) `static struct item g = {1, 2};` (d_global)
| text | result | s |
|---|---|---|
| base d_global (`main`: `use_owns()`, `use_reads()`, `nothing()`, `check(g.id == 1)`) | 1 error, the check: `owns(g)` returns without saying `g.id` | 32.7 |
| e_ok (program_start and `use_owns` at the half, `main` rows `>=`) | the same 1 error, as today | 28.1 |
| e_nothing_only (program_start at the half; `main` calls only `nothing()`, then the check) | verified: a call with no atom on `g` keeps the value | 30.7 |
| e_w_store (callee writes `g.id` through a cast) | the store row, and the check | 39.7 |
| e_vac | `false` and the check | 29.9 |
| e_w_progstart_write (program_start left at `write`, the rest changed) | **verified** | 34.3 |
| f_ps_write_mainstore (`main` stores `g.id` after `program_start` left at `write`) | **verified: the silent site** | 36.3 |
| f_ps_half_mainstore | 1 error, the store row | 33.8 |
Today no function but `main` knows anything of `g` without a contract; Part M keeps that (no unit writes `g.id`, but no new row).

## (e) a list node (e_list; generated, NOT run in Silicon)
[R] A predicate body may not hold `owns` (error #cerastes-predicate, record 0070 item 1), and `owns_block` beside `owns` is refused, so
the case "owns(*n) beside owns_block" cannot be written. A node with an `owning` member cannot be a predicate (M8). With
`return n == 0 || (cerastes_owns_block(n) && list(n->next));` the body takes `acc` of every leaf at `write` (`vpr/e_list.vpr` line 33):
C heap, so Part M changes nothing there. [I] After an `unfold` a callee with `owns(*n)` behaves as b_ok's heap caller.

## (f) step 0 of il-analyst-l-b: two atoms of one contract, with and without the fact `x != y` in `f`'s `requires` (2026-12-28)

Method [R]: non-`const` twins (`il-analyst-l-b/probes/h{1..4}.c`) lowered by `frozen/c7` (base + Part P) through the hook; edited by
`il-analyst-l-b/hand/{edit,h}.py`; Silicon through `il-analyst-l-b/vrun.sh` (memrun), 2 at a time. Texts and outputs `il-analyst-l-b/hand/*.vpr[.out]`;
`python3 -I il-analyst-l-b/collect.py` prints every error with its Viper line. Load average about 100 (other sessions): times 19 to 107 s, not comparable.
(i) `f(p,q) requires(owns(*p) && reads(*q)) ensures(same)`, `struct pos {const int x, y;}`, `f(&s,&t)` and `f(&s,&s)`. (ii) `struct rec {const char name[8]; int n;}`
under `owns(*a) && owns(*b)`, called likewise. (iii-a) `requires(owns(*p)) ensures(owns(*p) && owns(*q))`; (iii-b) the same with `&& p == q` in the `requires`; `f(&s,&s)`.

| text | base (no const) | Part M without the fact | Part M with `x != y` |
|---|---|---|---|
| (i) f | verified | **1 error: f's return row `p != q`** (`permission`, "may be the same object"): a correct `f` rejected | verified; `assert false` in `f` fails (not vacuous) |
| (i) `f(&s,&t)` / `f(&s,&s)` | ok / call row `s != s` | ok / call row | ok / call row (no other error) |
| (ii) f | verified | **verified** (Silicon gets `a != b` from `n` at `write`) | verified; `assert false` fails |
| (ii) callers | call row on `f(&s,&s)` only | the same | the same |
| (iii-a) f | 1 error: `returns *q without holding it` (the liveness out-amount) | the same 1 error | the same error in f, **plus an error of category `internal` at the caller** ("Silicon's own check of the precondition of `f`") |
| (iii-b) f | the same 1 error | the same 1 error | **f verifies vacuously; the ONLY error is the `internal` precondition at the caller** |

Readings:
- The fact is needed for a pair where both cells of the row can sit in one cell AND no other row of the pair separates them: (i) yes; (c_allconst, section (b)) yes; (ii) no
  (harmless if stated: both halves of (ii) verify).
- (iii): the sum rows are not what catches it. The LIVENESS fraction does (two returned atoms need two liveness amounts, one is held): `permission`, as today.
- **State the fact only for a pair of two `requires` atoms** (the pairs the caller's own rows name). For a pair with an `ensures`-only atom the caller has no row, so the Viper
  `requires` surfaces as `internal`, and the draft's sentence "every caller proves it already by the row it has today" is false there.
