# il-analyst-p report 1 (S15 session 1): a cheaper text for the freeze of an array

**Outcome.** Use candidate D: each array leaf's two quantified `exhale`s become one call of a method `fz_arr_<t>(r, N)` that has a body, so Silicon proves it. The cost is back to the base's or below it. The exits and loop rows stay as they are.
Your lowering already writes this text: a build of 12:26 local emits, for `dyn`, `cstr` and `cst` in both modes, the same lines as my measured D files (only the method's position differs) [R].

All times [R]: direct Silicon on mborland@192.168.1.167 (i9-11900K), 16 verifiers, 4 runs at a time, 10 GB scope, one run per cell (no repeats), seconds. Boot ID `b6e70ab3-...` unchanged. Files and results: `$S/il-analyst-p/b*/results.tsv`, `out/`.

## Times (c23 / c++20)

| Program | base | l1 (quantified exhale) | D | D as built |
|---|---|---|---|---|
| dyn_arrays_const (the slow one) | 36.6 / 45.5 | 230.0 / 233.9 | 32.7 / 33.1 | 33.1 / 32.9 |
| cstr (20-char const string, a `len` callee) | 107.2 / 91.2 | **not done at 600** / not run | 37.4 / 30.4 | 39.3 / 38.5 |
| cst (struct, two array members) | 11.5 / 10.0 (non-const copy) | 18.5 / 15.7 | 13.4 / 9.2 | 12.1 / 12.0 |
| n3 (one array of 3, a loop) | 9.5 / 8.9 | not run | 9.6 / 9.1 | - |
| m2 (three arrays of 2), c23 | 7.2 | not run | 8.0 | - |
| T-L, the 26 runs that have a frozen array: sum (max) | 227.0 (16.5) | 264.4 (19.6) | 225.3 (13.0) | - |

T-L: D, l1 and base give the same verdict in all 26 pairs. The other 6 T-L runs have no array, so D does not change their text.

## Where the cost is (dyn, c23)

| Text | s |
|---|---|
| l1 without the freeze's `internal` asserts / without the exits' exact rows | 226.5 / 227.6 |
| l1 with the arrays' exit rows removed (freeze kept) | 29.5 |
| l1 with no freeze and exits at the half (1 error, expected) | 55.4 |
| one array only frozen (a / b / d) | 41.4 / 49.9 / 41.2 |
| exits without marked asserts / without exhales / per element | 213.8 / 189.4 / 220.9 |

The freeze rows are cheap. The cost is every permission check made after the quantified `exhale` (at the exits), and it grows much faster than the number of frozen arrays. No change of the exit rows alone helps. [I] Reason: the quantified exhale leaves each chunk with a conditional remainder, while the call takes the permission whole and hands back a fresh chunk at `write / 2`.

## Candidates (dyn, c23 / c++20)

| Candidate | s | Note |
|---|---|---|
| A, per element `exhale` | 52.2 / 37.7 | cstr 96.7 / 87.8; its altered copies took up to 326 s; text grows with N |
| Ax, A plus per element exits | 49.9 / 35.0 | |
| B, one `forall` for both fields | 234.9 | no gain |
| C, each element behind its own store | 37.4 / 32.5 | cstr 84.2 / 75.0; **weakens the guard**, see below |
| D, method with a body | 32.7 / 33.1 | recommended |
| E1 trigger on the field / E2 guard as a disjunction / E3, E4 value asserts first | 421.6 / 223.9 / 228.2, 234.0 | no gain |

D first failed with "Method might not terminate": the method needs `decreases` (not `decreases _`) so that a measured caller may call it.
C is out for soundness reasons too: element 0 is halved first, so an exit between stores passes the exact row `perm(..0..) == write / 2` (`n3`, `n16`, `cstr` `C.early` verified).

## The text (byte for byte; `int`, other cell types change the suffix)

    method fz_arr_int(r: Ref, n: Int)
      requires forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).v_int)
      requires forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).d_int)
      ensures forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).v_int, write / 2)
      ensures forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).d_int, write / 2)
      ensures forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> (loc(block_of(r), k).v_int == old(loc(block_of(r), k).v_int))
      ensures forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> (loc(block_of(r), k).d_int == old(loc(block_of(r), k).d_int))
      decreases
    {
    }

Call, in the place of the two `exhale forall` rows (the `internal` rows in front stay): `fz_arr_int(v_a__4, 2)`; a structure's array member: `fz_arr_int(fz__0, 3)`. N is the allocation's count.

## Altered copies (D): each fails at its own row

Store row behind the freeze (`perm != write`), a quarter share kept before the exit (insufficient permission), exit rows before the freeze (`perm(..) == write / 2`): all hit, on `dyn`, `n3`, `n16`, `cstr` (all three), `cst` (store only), `const_obj_local_arrays`'s function-pointer table (all three). `$S/il-analyst-p/check.py b9|b12`.
My `cfp` probe was wrong (fails in the base too); `const_obj_local_arrays` stands in for the function-pointer table.
## Part L's own tests with a frozen array (one mode each: `.cpp` in c++20, the rest c23)

D: 13 of 13 verified. 8 of 8 negatives fail at the same assertion as l1. Seconds, D / l1 / base (where the base accepts the program):
array_loop 11.5/11.6/11.0, arrays 13.3/20.7/15.5, constexpr 12.6/14.8/-, copy 21.4/20.3/-, dynamic 16.7/15.4/13.4, exit_before 9.7/10.1/7.9, lend_twice 14.2/20.6/-,
loop_body 6.2/9.4/9.6, struct 27.1/45.1/-, switch_body 14.7/15.9/-, switch 10.5/9.1/8.1, switch_leave 12.0/10.9/10.2, param_struct 9.5/8.4/-.

## What changes

- **Record 0078 item 2, "Lowered"** (rule text: yours/the owner's): "an array leaf's half is given up not by an `exhale` but by a call of `fz_arr_<t>(r, N)`, a method with a body that Silicon proves: it requires the two quantified permissions at `write` over `[0, N)` and ensures them at `write / 2` with every value and flag as before". Scalar leaves, exits and loop rows unchanged. No `inhale`, no axiom, nothing trusted.
- **Item 13:** besides the `exhale`s, a call `fz_arr_<t>` is a freeze; the lint pins the method's exact text (a bodiless or trusted-contract one would have its `ensures` assumed) and refuses a call anywhere else.
- **Lowering:** `freeze_rows`' array branch plus one method per element cell type; `call.precondition` mapped `internal`; the method's own `not.wellformed` / `postcondition.violated` mapped `internal`. N must equal the allocated count (the exits' exact row sees element 0 only).
- **`$S/tools/unfreeze.py`** must also drop the calls and the method [I].

## Not measured

- N = 64: one array of 64 did not finish in 315 s in base, A, C or D (stopped), so the program is slow without any freeze; A's turning point was not found. Three arrays of 8, 16, 64: stopped, not measured.
- A full run of the changed lint or `run_tests.py`: not run by me.
- Negatives and T-L on the built lowering: not run; D there is my hand-edited text (same lines as the build for the three programs compared).
- No process of mine is left on either machine; the lane `~/cerastes-lanes/s15` keeps `tools/` and `work/`.
- No counsel call (D was clearly ahead).
