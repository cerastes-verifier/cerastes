# il-analyst-O3, report 1: audit O's B1 to B4, and pr3/pr4 (S21 session 1, Part 2)

W = .claude/worktrees/s21, S = W/build/s21/s1, D = S/il-analyst-O3.

## Outcome
- B1 to B4 verify (C23, C++20). pr3, pr4 and the two twins (`member_no_value_read`, `member_dangling_read`) now give the
  base's outcome and rows in both modes; the extra `leak` row is gone. pr1, pr2 verify.
- **Right programs that the base verifies and this build refuses remain** (the owner question below): the loop's use of
  the member is never executed, the member (or a block of its path) is null or has no value at the entry, and the loop
  drops the parent.
- Final code: W/src/vir/lower.cpp, W/src/viper/selftest_cases123.inc; frozen S/frozen/o7 (same lowering as o5, on which
  the lane runs were made; pins byte-identical). Not committed. Lint not edited.

## Why pr3 had a leak row
Your guess was that a false ghost leaves a trace. It does not: **the ghost was true.** It is `(g0 && p != null) ==>
held`, so vacuously true where `a.b->x` is null (pr3's `malloc` may fail). The closure was on; the loop head havocs the
member, so the invariant says "we hold the block at `x`, whatever `x` is"; the body frees `a.b` without freeing `x`; the
back edge's `forperm` row finds the block. Evidence: D/pr/h1_pr3_x_never_null.c (pr3 with the fail path returning)
verified under o4; the failing line of pr3 under o4 is the loop's `forperm` row. Where the ghost is false the guard is
false in every row; what stays textually is `lpb_`/`lob_` of the parent site (reassigned before they are checked) and
triggers.

## What changed
1. B1: the root local's type is not counted. An address-taken root still counts, through its `Deref`
   (D/taken/t02 emits `lpb_0`, `lpb_1`; t03, without `&v`, `epb_0` alone).
2. A closure below a block that the base gave no places is taken in only if the loop uses the member first: an
   invariant, measure, ghost condition, callee `requires` or the first access in program order is a load whose value is
   used. **New since your message:** a load that is only compared (`==`, `!=`, a condition) does not count. A store
   first, or no use: the base's Viper.
3. A closure taken in gets the entry ghost. `leaves_by_goto` moved.
4. Tried and reverted (o6): ghost also false where a block of the path is absent at the entry. It cured the parent-null
   program below, but turned Part 2's `owning_field_loop_owner_nulled` (both modes) and the auditor's e06f, g05r, h01r
   from verified to `invalid-free` (`v->b` from `calloc` may be null there too).

## For the owner
Smallest, member null (D/w/u2_null_flag_free.c): `a.b = calloc(..)`, `int off = 0;`, loop
`if (a.b != NULL) { if (off) { free(a.b->x); } free(a.b); a.b = NULL; }` under `i == 0 || a.b == NULL`. Base verified,
o5 `leak` at the loop's brace.
Smallest, parent null (D/w/v2_parent_null_then_free.c): `a.b = NULL` at entry, the same loop with a dead `*a.b->x = 2`,
and `if (a.b != NULL) free(a.b);` after it. Base verified, o5 `leak`, o6 verified.
Also u1 (dead write), u5 (`x` freed or null), u6 (dead by `requires flag == 0`).
Reason: the loop's code has the pin's shape (`chain_null_owner`: `x` null at entry, the loop frees it) except that the
use never runs; Silicon holds an arbitrary `x` at the head, so the block behind it must be held and then given back.
Fail-closed (a refusal). A possible cure, not built and not measured: where the member is null at the entry and the loop
never stores it, an invariant "stays null" instead of the closure.

## For the lint owner: the emitted form (unchanged from o4)
Per taken-in closure site k of loop n: `var hdb_k__n: Bool`, assigned exactly once, before the `while`, after the earlier
sites' entry rows and before this site's `lpb_`/`lob_` (or `epb_`/`eob_`): `t__A := <p>` (Ref), `t__B := <guard without
the ghost>` (Bool), `hdb_k__n := (t__B && (t__A != null)) ==> (C)`, C a conjunction of: well-formedness of `t__A`;
`perm(loc(block_of(t__A), -1).tok) == write`; `offset_of(t__A) == 0`; `lvloc(block_of(t__A)) == loc(block_of(t__A), -2)`;
`perm(lvloc(block_of(t__A)).lv) == write`; the block's lengths; per cell `!((perm(v) != write) || (perm(d) != write))`;
`!=` separations from the loop's places, the earlier sites and the owners. No field of the block is read, nothing is
assumed. The site's guard is `hdb_k__n && <guard>` everywhere; a closure below it starts with the same `hdb_`.
Example: D/corpus-o5/tests/memory/negative/owning_field_loop_chain_null_owner_false_alarm.c.c23.vpr.

## For the record (item 2)
"A closure behind a block whose pointer may be written by the old test is taken into the loop only if the loop uses the
block that is there when it starts: an invariant or a measure reads through the member, a callee holds a block through
it, or the loop's first access to the member loads it for more than a comparison. It then stands where, at the loop's
entry, it was not reached or its pointer was null, or where the function held its whole block apart from the blocks the
loop holds already (a ghost taken once). Elsewhere it is left out, as before this record."

## Measured (lane, `lane.sh` -> `lane_verify.sh` / `lane_silicon.sh`; results D/res-*, logs D/laneout)
| what | result |
|---|---|
| pr1 to pr4 and the two twins, C23 and C++20, base and o5 (D/res-o5*, `D/rows.py`) | 12 of 12 pairs: same outcome and rows as the base |
| counsel's P1 to P3q (D/p: c1, c2, c2r, c3, c3q, c3qq) | all verified; base refuses c2r |
| reachable-branch variants (D/w, D/res-w-*) | u4, u7 verified on both; u3, w2 refused by both; w1 base refused, o5 verified; u1, u2, u5, u6, v2 base verified, o5 refused |
| residue probes r1 to r5 | r1, r2, r4, r5 refused and r3 verified, as on the base |
| auditor's programs (o4, Viper of o5 identical but c2r; `D/compare.py`) | 88 of 92 compared (the rest are Part 2 tests); 10 differ from p2, below |
| the 3 pins, both modes | 6 verified |
| Part 2's 46 tests C23, 34 changed ones C++20 (o4, Viper of o5 identical; `D/expect.py`) | 80 runs, 4 not as `expect:` (two twins, below) |
| corpus o5 against c2-regen/vpr, 19,961 programs | only the 3 pins differ; 36 not in the base are the 9 new tests |
| VIR self-test, final | 6253 lowering, 2012 rejection, 0 problems |
| Silicon on the 26 `lown_` cases, final form | 24 verified, `double_free` and `leak` error as intended |

Differences from p2 among the auditor's programs: k01r, d01, d02s, d03 error -> verified (as base); d02r loses
`permission@19` (as base); p2c_direct_inv_cellvar verified -> `invalid-free` (base refuses it too); h01a `leak@30` ->
`@32`; r11, r15 (wrong) more rows.

The two twins whose lines move (yours or test-mutator's):
- `negative/owning_field_loop_chain_nulled_leak_leaf.c`: `leak@44` in place of `@41`.
- `negative/owning_field_loop_chain_cell_write_leak.c`: `leak@45`, plus `invalid-free` @46 (three) and @47 (the loop
  stores `x` before reading it, so it is not carried). A twin that reads `x` first would keep one line.

New self-test cases: `lown_out_root_type_store`, `_uninit_leaf`, `_dangling_leaf`, `_dangling_by_name`, `_overwritten`,
`_compared` (the pr3 property: no `hdb_`), `_dead_use` (taken in, ghost false, verified), `lown_live_not_last`.

## Not done or not as asked
- check.sh, run_tests.py, any local verifier: not run.
- counsel: one call (S/counsel-il-analyst-O3-1.md). The "first load" test and the compare rule are mine.
- Lane: more than four of my runs at once several times, for some minutes each (up to about eight: extra Silicon
  probes beside the running lists, and a stopped runner's jobs finishing on the box). I used `cd` once, into my own
  worktree, in the first part.
