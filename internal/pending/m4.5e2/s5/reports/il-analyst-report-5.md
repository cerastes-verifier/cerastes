# il-analyst-4, report 5: H1 lowering STEP B (the rows)

Worktree m4.5e2-s3, HEAD 13720dfe plus uncommitted edits. No commit, ref, stash. No process left running. All runs under build/m4.5e2/s5/run.lock.

## Result

Step B is built and green: the counted view's text, free's rows (S2), the free view's quantified `requires` (S1), the range sequencing access (S4), the `len == 1` user rows (S3, S5, S6) and `flag_follows` (S8) are in. S7's loud guard stays. **Silicon was not run on anything** (not in the briefing): every "verify" case below is verified only as far as the self-test's position-map checks go.

- Build (`flock ... cmake --build build/cmake -j16`, -Werror): green. `scripts/format.sh --check`: `102 files conform`.
- Self-test (build/m4.5e2/s5/selftest-B.log): `cerastes-vir-selftest: 4135 lowering cases written to build/vir-selftest, 755 rejection cases checked, 0 problems`. Lowering 4111 -> 4135 (+24 new `h1_*` cases); rejection 765 -> 755 (the 14 step-A `h1a_loud_*` cases for S1 to S6, S8 and the counted contract are gone, 4 S7 placeholders added). **The floors move: `VIR_CASES_MIN` (scripts/check.sh) 4111 -> 4135 and the pin in scripts/test_run_tests.py** (orchestrator's).
- Neutrality: `diff -rq build/m4.5e2/s4/final/vir build/vir-selftest | grep -v '^Only in build/vir-selftest' | wc -l` -> 0. 48 "Only in" lines = 24 new cases x (.vpr, .vpr.map). Every existing case byte-identical.

## Functions changed (one line each)

src/vir/lower.cpp:
- `Lowerer::block_pure`: params `count`, `whole`: `len(block_of(p)) == count`, or no length fact (`whole`), else today's `block_lens`.
- new `Lowerer::block_forall`: `forall k :: { loc(block_of(p), k) } 0 <= k && k < hi ==> body` (the shape of `range_perm`).
- `Lowerer::block_conj`: params `count`, `whole`: `len == n` (counted), the `v_`/`d_` permissions via `range_perm(p, 0, hi, ...)`, and the range under the flag via `block_forall`; returns before the one-cell code.
- `Lowerer::block_atom` (S1): the count is lowered with `lower(*e.b, ...)`; `whole` = `cf_->deallocates && array_allocated(pointee)`; both require `BlockMode::Uninit` (else an internal error); the counted atom in CMode Call/Ret stays an internal error (unreachable by check_program K1/K3); the step-A guards at both sites removed.
- `Lowerer::block_rows` (S2, S3): new trailing param `loop_site`; for an array-allocated pointee: a call/return/loop site gets the `permission` row `len(block_of(p)) == 1` in place of the `internal` lens row (after the liveness rows, before the cell rows); a `free` gets, in place of the lens row and the cell rows, two marked range rows (`v_`, `d_`) and the pure range row through the sink `adda`, then returns. `adda == nullptr` or mode not `Uninit` for a free: internal error.
- `Lowerer::call` sequencing (S4): a `deallocates` callee with an array-allocated pointee registers ONE `Acc::Atom` (`place = place_now(ptr)`, `count = len(block_of(place))`, `owns`, `field = elem_fkey(pointee)`) in place of the cell; the liveness registration is unchanged.
- new `Lowerer::owner_one_object_row`; called at the end of `global_owner_rows`, `leaf_value_rule`, `owning_rows` (S5): `emit_ending_assert (nv != null) ==> len(block_of(nv)) == 1`, `permission`, after the offset-and-token row.
- `Lowerer::owner_rows` (S6, owner): for `lo.full` and an array-allocated pointee, an ending `permission` row `(held or nn) ==> len(block_of(v)) == 1`, after the "whole allocation" row (it is the guard of the automatic invariant `block_lens`, which is stated only for `lo.full`).
- `Lowerer::wblock_rows` (S6, written site): passes `loop_site = true` to `block_rows`; the step-A guard removed.
- `Lowerer::flag_follows` (S8): returns `nullptr` for an owner whose pointee is array-allocated (no error).
- unchanged: `array_allocated`, `pointee_of`, `array_allocated_loud` (used by S7 only), the S7 guard in `loop_places`.

src/viper/selftest_cases17.inc: `heap_alloc_counted_view`'s reason text is now the Viper lint's pinned text (`...typed view: an array of `T` of n elements, record 0065 item 16`); new `heap_free_array_view` (a `heap_free_view` with the lint's length-generic reason text).
src/viper/selftest_cases46.inc: rewritten (see cases).
Unchanged this step: vir.h, vir.cpp, check.cpp, selftest.cpp.

## The new rows, as emitted (build/vir-selftest, line numbers of the named case)

`h1_counted_view_roundtrip.vpr:37` (counted view, `p_n__0` is `n`; `Uninit`, no flags):
```
ensures (!(res == null)) ==> ((... (res != null) && WF(res)) && (offset_of(res) == 0)) && acc(loc(block_of(res), (-1)).tok)) && loc(block_of(res), (-1)).tok) && (lvloc(block_of(res)) == loc(block_of(res), (-2)))) && acc(lvloc(block_of(res)).lv)) && (len(block_of(res)) == p_n__0)) && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> acc(loc(block_of(res), k).v_int))) && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> acc(loc(block_of(res), k).d_int))) && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_int ==> (((-2147483648) <= loc(block_of(res), k).v_int) && (loc(block_of(res), k).v_int <= 2147483647)))))
```
(the text matches S53's hand-written `a_ok.vpr` conjunct for conjunct; plus `requires ((-2147483648) <= p_n__0) && (p_n__0 <= 2147483647)` for the int formal, then `requires 0 <= p_n__0`.)

Same file, the free view (`method f_free__1`, `requires`, no `len == 1`):
```
... && acc(lvloc(block_of(p_ptr__0)).lv)) && (forall k: Int :: { loc(block_of(p_ptr__0), k) } ((0 <= k) && (k < len(block_of(p_ptr__0)))) ==> acc(loc(block_of(p_ptr__0), k).v_int))) && (forall ... acc(loc(block_of(p_ptr__0), k).d_int))) && (forall ... (loc(block_of(p_ptr__0), k).d_int ==> (range of v_int)))
```
Same file, `free(p)`'s rows after the existing WF, token, offset, liveness-equation and liveness-permission rows (in that order):
```
if (!(v_p__1 == null)) { t__3 := v_p__1 }
if (!(v_p__1 == null)) { assert forall k: Int :: { loc(block_of(t__3), k) } ((0 <= k) && (k < len(block_of(t__3)))) ==> acc(loc(block_of(t__3), k).v_int) }   // invalid-free, "frees `p` without owning all of it: `*p` is not owned here", insufficient.permission
if (!(v_p__1 == null)) { t__4 := v_p__1 }
if (!(v_p__1 == null)) { assert forall ... acc(loc(block_of(t__4), k).d_int) }   // same
if (!(v_p__1 == null)) { t__5 := v_p__1 }
assert (!(v_p__1 == null)) ==> (forall k: Int :: { loc(block_of(t__5), k) } (0 <= k && k < len(block_of(t__5))) ==> (loc(block_of(t__5), k).d_int ==> (range))))   // internal
```
(as emitted these are on separate lines; map rows at vpr lines 82, 88, 93 in `h1_index_at_n`.)

`h1_unsequenced_free.vpr` (S4), the rows before the read's use, the free pairing row names the range:
```
assert (!(v_p__1 == null)) ==> (lvloc(block_of(v_p__1)) != lvloc(block_of(v_p__1)))      // "uses `p`, whose object the call to `free` may end"
...
assert (!(v_p__1 == null)) ==> (!(((block_of(loc(block_of(v_p__1), offset_of(v_p__1) + 1)) == block_of(v_p__1)) && (offset_of(v_p__1) <= offset_of(loc(...)))) && (offset_of(loc(...)) < (offset_of(v_p__1) + len(block_of(v_p__1))))))   // "accesses `p[1]`, which the call to `free` may change"
```
The pairing reads the non-literal count `len(block_of(p))` (the `in_range` text above is the confirmation asked for).

`h1_owner_receives_array.vpr:69` (S5):
```
if (!((t__1 != null) ==> ((offset_of(t__1) == 0) && (perm(loc(block_of(t__1), (-1)).tok) == write)))) { assert false }
if (!((t__1 != null) ==> (len(block_of(t__1)) == 1))) { assert false }     // permission: owning `v` receives the start of an array: an owner holds one object (an owner of an array: M8)
```
`h1_uncounted_callee_array.vpr:74` (S3 at a call; after the liveness rows, before the cell rows):
`assert (!(v_p__1 == null)) ==> (len(block_of(v_p__1)) == 1)`   // "passes `p`, which may be an array of objects, where one object is owned"
`h1_return_array_under_uncounted_ensures.vpr:71` (S3 at a return): `assert (!(res == null)) ==> (len(block_of(res)) == 1)`   // "returns `p`, which may be an array of objects, where its contract promises one object"
`h1_owner_interior.vpr`: the offset conjunct row stands at vpr L73 and the `len == 1` row (line 75) after it, so an interior pointer fails once, at the offset row (T6).

## Cases (all in src/viper/selftest_cases46.inc; 24 lc + 4 rh S7 + 16 rc of step A)

Verify (expect: verified): `h1_counted_view_roundtrip` (also text-checks `len(block_of(res)) == p_n__0`, cells over `[0, n)`, no `len == 1`), `h1_zero_count`, `h1_sequenced_free_twin`, `h1_owner_one_object_twin`, `h1_uncounted_callee_one_object_twin`, `h1_return_one_object_twin`, `h1_one_object_beside_array`, `h1_other_type_unchanged` (text check: `len(block_of(p_ptr__0)) == 1` in exactly one free view, long's, int's quantified), `h1_long_and_long_long` (text check: the `long long` free is quantified, no `len == 1`).
Fail: `h1_index_at_n` (out-of-bounds), `h1_read_before_write` (uninitialized), `h1_free_then_write` (permission, T1), `h1_free_interior` (invalid-free, offset row, T6), `h1_leak` (leak), `h1_double_free` (invalid-free, token row), `h1_free_partial_range` (`fail_only` invalid-free "without owning all of it", index 0 of 2), `h1_unsequenced_free` (`fail_only` unsequenced index 0 of 2, + `require_map` and a text check that the row ranges over `len(block_of(p))`), `h1_owner_receives_array`, `h1_owner_global_receives_array`, `h1_owner_leaf_receives_array`, `h1_owner_field_via_pointer_receives_array` (S5, permission), `h1_owner_interior` (permission, "not the start of a block"), `h1_uncounted_callee_array` (S3 call), `h1_return_array_under_uncounted_ensures` (S3 return).
rh (S7 only): `h1a_loud_loop_place_S7`, `_written_site_loop_S7`, `_loop_owner_S7`, `_flag_follows_S7`.

Mutation checks (temporary edits of lower.cpp, restored; the final file is byte-identical to the one that passed): with S2's two marked rows, S3's row and S5's row switched off, the self-test reported 7 problems (h1_free_partial_range, the four S5 owner cases, h1_uncounted_callee_array, h1_return_array_under_uncounted_ensures). With S4 switched off alone, my first version of `h1_unsequenced_free` still PASSED (the `require_map` row also exists for the one-cell registration), so I added the text check; with it the S4-off build fails exactly `h1_unsequenced_free`. S1's cases are pinned by text checks (`h1_counted_view_roundtrip`, `h1_other_type_unchanged`, `h1_long_and_long_long`).

## Findings

1. **T2 is masked by the liveness row in lowered programs** (fail closed, not a hole in this step): any access to `p[1]` uses `p`, and the liveness registration (unchanged) already gives the unsequenced row `lvloc(...) != lvloc(...)` that fails first at the same line. The range registration adds the second row ("accesses `p[1]`...") that S53's hand-written `d_seq_t2_first_slot_only.vpr` lacked. The case therefore pins the registration by the map row's condition (text check), not by which row Silicon reports.
2. The S7 guard fires for EVERY local pointer (owners, unused holders, written-site variables included) of an array-allocated type declared before ANY loop of any function in the unit. So S6's rows (written site, owner) and S8 are built but **cannot be reached by any case until step C**; their evidence is step C's loop cases. I did not try a global-pointer loop.
3. `lint_viper.py` (it has uncommitted edits in this worktree, not mine) reports **53 problems in the 24 `h1_*` files** (`python3 scripts/lint_viper.py build/vir-selftest/h1_*.vpr`); check.sh runs it over build/vir-selftest, so this blocks check.sh until the lint owner acts. Classes: (a) the counted view header: `method f_malloc__0 is not the trusted typed view of decision 0047 ...` (the lint's pin is the preview scripts/testdata/heap_views/malloc_counted_int.vpr; the emitted text differs by the extra formal-range `requires ((-2147483648) <= p_n__0) && ...` and by the emitter's full parenthesization); (b) `forall outside the shapes of decision 0059 ... over a block term B with literal bounds` at the counted view's `ensures` (bounds `p_n__0`) and the free view's `requires` (bound `len(block_of(p))`); (c) the marked rows of an ordinary range-atom call (`take(p)`, record 0060) over a call-row temp that is a copy of a pointer variable are reported as "marked row over the whole block ... `t__1` is not assigned ..." (`pointer_copy_source(...) is not None` triggers the whole-block rule for every pointer-copy temp, h1_free_partial_range lines 79/85/93/94): that is a false alarm for a borrow, which the merge sort needs. The emitted view texts in build/vir-selftest/h1_counted_view_roundtrip.vpr (lines 37, 46) are the lowering's text for the lint owner to take.

## What step C needs

- Replace S7's guard (`loop_places`, `array_allocated_loud(v.type.pointee, ...)`, lower.cpp about 22600) by item 19's range place; S6 and S8 are then reached: add cases for a written site `invariant(owns_block(p))` over an n-slot `p` (expect `permission`, "this loop's invariant takes `p` as one object, but it may be an array", entry and back edge), an owner a loop carries (same text, from `owner_rows`), and the `flag_follows` verify case. Turn the four `h1a_loud_*_S7` rh cases into the loop cases (`h1_loop_fill_and_sum`, `h1_loop_write_past`, `h1_loop_over_range_param`).
- The S7 guard also covers holders and owners (see finding 2): the holder path needs the `HeapHolder::arrs` entry of the design note section 4 item 5.

## Questions for the orchestrator (fail closed or unsound first)

- Q1 (fail closed): Silicon not run on the 24 cases. The first positive emit decides step A's two UNCLEAR points (Silicon derives distinctness of a counted result; the quantified `requires` of the free view). Run `scripts/run_tests.py` on the new files under the lock, or resume me.
- Q2 (fail closed): wording. I used the record's texts verbatim; the call text has no callee name ("passes `p`, which may be an array of objects, where one object is owned"), unlike its neighbours ("calls `g`, which needs ..."). Say if you want `calls `g`, which needs one object, but passes `p`, which may be an array`.
- Q3 (fail closed): S6's owner row is stated only for `lo.full` owners (the only ones whose carrier states `block_lens`); I did not read `owner_invariants` beyond that.
- Q4 (fail closed): the lint (finding 3).
- No unsound finding in this step. The one place a miss would be unsound (S2/S4) is pinned by the mutation checks above.

Evidence files: build/m4.5e2/s5/selftest-B.log, build/vir-selftest/h1_*.vpr, build/m4.5e2/s5/il-analyst-4-state.md.
