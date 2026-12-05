# il-analyst report 8 (session 5, instance 7): the audit's fix batch on the lowering side (issues 1, 2, 4)

Files changed (mine): src/vir/lower.cpp, src/viper/selftest_cases47.inc (4 new cases), and `scripts/format.sh` reformatted
src/viper/selftest_cases46.inc and selftest_cases47.inc (they were NOT conformant at the H1 commit: `format.sh --check` named both;
layout only, no content). No commit/ref/stash. No process left running.

## Issue 1 (fixed): the loop place's guards get a null test on the other root

Functions changed (src/vir/lower.cpp):
- `loop_places`, heap section, the token place's `pl.gt` (line 22806-22817): the disjointness conjunct
  `block_of(hb) != block_of(o.lroot)` becomes, ONLY when `whole_place` (an array-allocated pointee),
  `o.lroot != null ==> block_of(hb) != block_of(o.lroot)` (the liveness rows' idiom, `lv != null ==> ...`). The one-object and
  struct places keep their text. The range place's guard `ha.guard = tp.gt && held` (line 22852) inherits it.
- `loop_places`, the harrs pass (line ~24456): the `block_of(h.bound) != block_of(harrs[hj].bound)` conjunct is
  `harrs[hj].hb != null ==> ...` when `h.whole || harrs[hj].whole`; otherwise unchanged.
- "the owner term" needed no change: `owner_bg` is `!ad` / `!ad && !cur` with `ad = gnull && ov != null && block == block`, which is
  already null safe (a null `ov` gives `!ad` true). The sites 22477 (`add_token` of a parameter's/global's token place) and the
  Part D struct-array guard (`ha.guard = gnull`) are not array-allocated places and are untouched.

One emitted instance (build/m4.5e2/s5/f7/d17_earlier_null_pointer.vpr line 99, a C test, d17 of the audit):
```
if ((((v_q__2 != null) && ((v_a__1 != null) ==> (block_of(v_q__2) != block_of(v_a__1)))) && tk_h2__0) && ((v_a__1 != null) ==> (block_of(v_q__2) != block_of(v_a__1)))) {
```
(was `(((q != null) && (block_of(q) != block_of(a))) && tk_h2__0) && (block_of(q) != block_of(a))`.) The owning-global shape, d4b line 150:
`if (((v_p__1 != null) && ((eb_1 != null) ==> (block_of(v_p__1) != block_of(eb_1)))) && tk_h1__0) {`.

Condition (a), neutrality: ran `scripts/regen_vpr.py --out build/m4.5e2/s5/regen-F -j 8` (8,308 files, 39 s) and
`python3 scripts/vprdiff.py build/m4.5e2/s4/final/regen build/m4.5e2/s5/regen-F`: "compared 8308 entries (8188 in both): **8188 identical, 0 differences**
... 0 allowed, 0 unexpected" (120 entries only in the new tree: the new H1 tests). Reason it holds by construction: a whole place exists only where
`array_allocated(pt)`, i.e. a counted allocation view of the type, which no program before H1 has. The VIR self-test baseline:
`diff -rq build/m4.5e2/s4/final/vir build/vir-selftest | grep -v '^Only in'` prints nothing.

Condition (b), why dropping the disjointness for a null other root cannot let two places hold one slot. The dropped conjunct says
only "the other place `o` is not on block B". If `o.lroot == null`, `o` holds no cell of any block, because every place of `o`'s root is off where the root is null:
- parameter or derived-key value place: `add_place` `pl.gv = rootref != null` (lower.cpp:22436, `if (!global)`); a global's address is never
  null, so there the added antecedent is a tautology and the guard is as before;
- parameter or derived-key token place: `add_token` `tp.gt = rootref != null` (:22471), and the later `&&`s only narrow it;
- heap place (a pointer local of the loop, including a whole place): `pl.gv = gnull` (:22745), `pl.gl = gnull` (:22748), `pl.gt = gnull` (:22799),
  with `gnull = hb != null` (:22687), `lroot = hb`; Part D struct-array parts `ha.guard = gnull` (:22878) and `ha.guard` of the harrs of a
  parameter `= gnull` (:22553, `gnull = rootref != null`, :22527).
So a null `o` contributes no `acc` for any slot at the entry, and when `o.lroot != null` the conjunct is exactly the old one. The antecedent `o.lroot != null`
and the place's own guard are evaluated on the same snapshot expression (`o.lroot` is the `hb`/`rootref` the place's `gnull` tests), so there is no state where
`o` is on and the conjunct is dropped. Cells of `o` reached through its root (`chain_ref`, members) are under the same `gv`.

(c) VIR self-test cases (selftest_cases47.inc, `nullroot` lambda, 4 new cases, all first-run-correct, no `expect:` edited):
`h1c_earlier_null_local` (d17's shape: `int *a = NULL; q = malloc_n(n)`, loop writes q[i] and `*a` under `a != NULL`; verifies),
`h1c_earlier_null_local_vacuity` (check(false) after the loop; fails with `check` at it), `h1c_earlier_null_param` (`r == NULL || owns_block(r)` in the
contract, token place of a parameter that may be null; verifies), `h1c_earlier_null_param_vacuity` (fails with `check`).
C level (ran, build/m4.5e2/s5/f7/, fresh `cerastes verify`): d17_earlier_null_pointer.c **verified** (4.85 s, was `permission` at :21); d4b_owning_global_contract_only.c
**verified** (6.9 s); d4c_owning_global_null.c **verified** (6.1 s); d17b (one object) still verified; twins with `CERASTES_CHECK(false)` after the loop:
d17_twin_false_check.c -> `:24: error: check: this check may not hold`, d4b_twin_false_check.c -> `:22: error: check ...`. (These C probes are scratch, not added as tests;
the orchestrator may take d17 and d4b as `tests/memory/heap_array_loop_*` pairs, they are correct programs with a false-check twin each.)

## Issue 2 (PIN, no code): the class, for the record

Class: **a pointer local whose pointee type is array-allocated in the unit (an integer element type that some counted `malloc`
of the unit allocates), that is not owning, not address-taken, not unused, and whose block's free token the function does not hold at the loop's entry (token ghost
`tk_<tag>` false) and that no other place covers**: its range place is off on the whole block (`whole_place` makes the one-cell place `cell_less`, and the range place's guard
is `tp.gt && tk`; lower.cpp:22726-22727 and :22845-22852 before this batch), so the loop gets no permission for `*r` even though the function holds the cell (the
instance: a pointer into a heap structure's `int` member, `r = &s->b`, where `s` is a one-object block of `struct pair`; `r` names no block with a token of its own, the cells are held by
`s`'s struct place under `s`'s name). The same holds for a pointer into a stack array or a global only where no other place covers it (those keep
their array/global places, so are not in the class). Evidence (ran now): d15b (the identical `f`, no array allocation in the unit) verified; d15c (the identical `f` plus
an unrelated `g` with `malloc(n * sizeof(int))`): `d15c_struct_member_ptr_array_unit.c:30: error: permission: writes `*r` without owning it` (fail closed: a verified
function stops verifying when an unrelated function is added to the unit, as the auditor said).
Workaround confirmed (ran): d16_struct_member_vacuity.c, the structure pointer `s` used in the loop (`s->a = i;`), plus `*r = 9;` and `p[i] = 1;`: the loop verifies up
to the deliberate `CERASTES_CHECK(i < 0)` (`d16...c:31: error: check: this check may not hold`, the vacuity probe), and the same file with that line removed
(build/m4.5e2/s5/f7/d16_noncheck.c) is **verified**. So with `s` used in the loop, `r` is covered through `s`'s struct place and the cells are held.
Fail closed (no wrong program verifies); the pin belongs to record 0065's loop paragraph as: "a pointer into a heap structure's integer member, in a unit that allocates arrays of that
integer type, keeps a place only if the loop also uses the structure pointer".

## Issue 4 (text): the whole-block deallocation view's own reason

Set in the lowering, src/vir/lower.cpp:29542-29557 (the `f.body == nullptr` copy of `trusted_reason`; the condition is `f.deallocates`, one pointer parameter,
`array_allocated(*pointee)`, the same test as the view's `whole` at the `owns_block` lowering): the reason's `; typed view: ...` tail is replaced by the exact string

    ; typed view: the whole block of `int` elements, every element owned (decision 0065 item 17)

(`int` is `Type::str()` of the pointee; backticks as the self-test's counted/free-array texts use; no byte count, which the lowering does not know and
which would not depend on the unit). Full emitted line (d17 .vpr): `// cerastes:trusted-contract vlibc: free ends the allocation ptr is the start of; free(NULL) does nothing (C23 7.24.3.3); typed view: the whole block of `int` elements, every element owned (decision 0065 item 17)`.
A `long` view in a unit where `long` is array-allocated gets `... of `long` elements ...` (seen in a case). A free view of a non-array-allocated type (`one long, decision 0047`) is unchanged.
The lint's G2 rule must accept this tail for a free view whose cells are over `[0, len)` (its former "one int, decision 0047" tag on such a view, and the helper's
`an array of `int`, length-generic, record 0065 item 17` in `heap_free_array_view`, selftest_cases17.inc:~97, and `scripts/testdata/heap_views/free_array_int.vpr:8` are now superseded: the lowering overrides
the helper's text, so the self-test's emitted files carry the new string; I did not edit the helper or the testdata (not mine)).

## Verification

- Build (-Werror) green; `scripts/format.sh --check`: 104 files conform.
- Self-test (ran, build/m4.5e2/s5/selftest-F.log): `cerastes-vir-selftest: 4166 lowering cases written to build/vir-selftest, 751 rejection cases checked, 0 problems` (4162 + 4 new). The floors
  (`VIR_CASES_MIN` in scripts/check.sh, the pin in scripts/test_run_tests.py) go to 4166: orchestrator's.
- `diff -rq build/m4.5e2/s4/final/vir build/vir-selftest | grep -v '^Only in'`: empty. Versus the pre-batch H1 output (build/m4.5e2/s5/selftest-C-out), 53 files changed: all differ in the
  free view's reason text; 8 of them (`h1c_alias_both_used`, `_vacuity`, `h1c_owner_beside_range_place`, `h1c_pointer_into_range_param` + `_past` + `_vacuity`, `h1c_two_blocks`, `_unfilled`) also in the
  null-tested guards (20 lines each), all two-pointer cases; the 4 new cases are the only "Only in" files.
- Silicon (ran, run lock, -j8, load average 1.75 before): all 55 h1*/h1c* cases (the 24 + 27 earlier, the 4 new) copied to build/m4.5e2/s5/selftest-F-case/: **55 passed, 0 failed, 0 skipped**
  (log build/m4.5e2/s5/selftest-F-silicon.log; about 2 min wall). No must-fail case verified.
- Regeneration: 8188 identical (above).

## For the orchestrator
- Fail closed throughout; nothing unsound found. Open question for the lint owner: the G2 rule must require the new tail for a free view of an array-allocated type (the VIR test helper text is overridden by the lowering, so the lint's testdata `free_array_int.vpr` should be regenerated to the new string).
- A residual of the same family I did NOT touch (stated for the record): a range PARAMETER place (`owns_range(a, n)`) whose base `a` may be null makes `heap_arr_range_hit` of a whole place unconstrained, so a whole place beside it can be off falsely (completeness only; I constructed no program).
- Not run: C++ variants of d17/d4b; full check.sh; lint over build/vir-selftest (lint owner's).
