# AUDIT H1 (M4.5e2 session 5) — soundness-auditor report (saved by the orchestrator from the auditor's hand-back, 05:51 UTC)

*(Note at the close: the probe directories this report names under `build/m4.5e2/s5/` (`audit-H1/`, `audit-H1r/`) and the snapshots `refs/tmp/e2-s5-*` were deleted at the session's cleanup; the probes that became tests are under `tests/memory/`.)*

**Verdict: no blocking finding.** No wrong program verified in 91 probe files. Four should-fix items (two false alarms on
correct programs, one incomplete encoder guard, one misleading trusted-contract text) and six notes. Time used: about 62
of 90 minutes; no extension. The advisor was not called.

Paths: session worktree SW = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3. Audit worktree
SW/.claude/worktrees/m4.5e2-s5-audit. Lines in snapshot 619fb64e (H1a); lint lines in 58c890a4 (H1L). Probes, emitted
Viper, outputs and logs: SW/build/m4.5e2/s5/audit-H1/ (95 MB, safe to delete).

## Issues

1. **Should fix — false alarm: a correct heap-array loop when an earlier pointer root may be null at loop entry.**
   lower.cpp:22797-22803 (the token place's guard `pl.gt` gains `block_of(hb) != block_of(o.lroot)` with no null test
   on the other root), :22845 (`ha.guard = tp.gt && held`), same shape at :24447-24452. For a null root `block_of(null)`
   is unconstrained, the guard cannot be proved, the place is off on that branch, the body has no permission for `p[i]`.
   Repro: d17_earlier_null_pointer.c (`int *a = NULL;` before `q = malloc(n * sizeof(int))`, loop uses both ->
   `permission: writes q[i] without owning it`, line 21; guard at d17_earlier_null_pointer.vpr:99); d17b one-object:
   verified; d4b/d4c (owning `int *` global in the contract, unknown or NULL): same false alarm; d4e (`g != NULL`):
   verified; d4d one-object: verified. Before H1 the guard only decided whether the token rode the invariant (harmless);
   now the cells ride on it. Fail closed, ordinary programs.
2. **Should fix — the unit-wide switch drops the loop place of a pointer into a heap structure's `int` member.**
   lower.cpp:22726-22727 (`whole_place` makes the place `cell_less`, no one-cell place) and :22841-22845 (range place on
   only where the token ghost holds; the member's block has none). Repro: d15b_struct_member_ptr_baseline.c verifies;
   d15c_struct_member_ptr_array_unit.c, the identical `f` plus an unrelated `g` calling `malloc(n * sizeof(int))` ->
   `permission` at `*r = 9` in the loop (the structure pointer not used by the loop; when it is, d16, fine). The record's
   list of pointers that keep today's places does not name this one. Form 1 holds per unit, but a verified function
   stops verifying when an unrelated function is added to its unit. No test has this shape.
3. **Should fix — `counted_size`'s effect test does not see effects inside a compound literal.** encode.cpp:22427 calls
   `first_effect`, which follows only `enk_operation` (:27228); the codebase has `literal_write_under` /
   `list_element_has_effect` (:19262-19289). Repro a1_literal_incr.c (`(int){n++} * sizeof(int)`), a2_literal_call.c,
   a3_literal_struct.c: all refused, exit 2, at the right line, but by check.cpp:5710 / :6416 ("reachable twice") with
   the generic text. Fail closed; the "two reads give one value" argument rests on a backstop in another layer; no test.
4. **Should fix (text) — the whole-block `free` view still says "typed view: one int (4 bytes), decision 0047".**
   encode.cpp:22143-22146 changes the reason only for the counted view; lower.cpp:9188 gives the deallocation view
   `requires` over [0, len) in an array-allocated unit. Evidence t_first_slot.vpr:113-116. Lint G2 accepts the tag. The
   stated justification of an assumed contract does not match what it assumes.
5. **Note — neither the T1 marked range rows nor the T2 range row is pinned by a C test or by the mutation run.**
   Dropping either marked range row of `free` is `same` in every must-fail file; weakening (bound, guard) is `same`
   except the two heap_array_free_in_expression_* files (`lost unsequenced@L20`); dropping or weakening the range
   sequencing row is `same` in both. T2: the liveness-use row reports first in all eight shapes tried; the range row is
   present with the right shape (s1_seq_alias_offset.vpr:110) and pinned by the self-test's text check
   (selftest_cases46.inc:378). T1: the real consumer is the view's `requires` (lint G2, exact). b9b_keep_slot_body.c (a
   callee with a body, `requires owns(*q)`, `ensures live(q)`) reports two `invalid-free` at the `free`, the second
   "frees `p` without owning all of it": a ready must-fail C test for that row.
6. **Note — refusal branches with no test:** encode.cpp:22408 (`__int128` element: r1_int128_element.c reproduces);
   :22462 ("cannot read in one type": a4_int128.c); :22375 (unfolded constant count: no spelling found);
   `reads_volatile` (:22269) dead as its comment says (a5b, a6b, a7, a8 refused at the declaration or type).
7. **Note — lint G1 admits a count range the encoder never emits** (lint_viper.py:4601, :4646: size_t's and int's; the
   int one only from the VIR self-test's hand-built view); both keep `requires 0 <= n`: nothing unsound.
8. **Note — no cross-view lint rule, and that is safe:** a counted `malloc` view of `int` with the older one-cell `free`
   view of `int` lints clean (m1_onecell_free_with_counted_malloc.vpr); the one-cell view keeps `len == 1` in its
   `requires`, so Silicon refuses the call for n != 1.
9. **Note — `expect:` lines of new tests edited after their first run** (heap_array_index_n.c, _zero_count_store.c,
   _read_after_free.c, _store_after_free.c: one category for another at the same statement); none went from an error to
   verified; existing tests changed only `Pins:` lines.
10. **Note — `heap_arr_range_hit` for a whole place (lower.cpp:26013) has no case**, and no state needs it (belt and
   braces).

## By brief item (summary)
1. Recognizer sound as built (one VIR count node; rows before the call: conversion, overflow, conversion, `0 <= n`,
   call; wider products, `__int128`, `_BitInt` refused; T3 key includes `counted`, t3a/t3b both orders). Gap: issue 3.
2. Checker: a counted atom unreachable from C elsewhere (u1 ensures, u2 invariant, u4 requires refused; u3 calloc
   refused; 16 h1a_check_* cases pass).
3. `free`: every slot consumed; row order token, offset, liveness, range rows; b1, b3, f1, f2, b2, b9b, e11, v2 report;
   v1 verifies; type key interned by (bits, signed): b8 (typedef, int32_t), r4 (wchar_t in C) report; b5 refused.
4. Sequencing: both rows emitted, range shape (issue 5).
5. `len == 1` rows: every consumer reports `permission` (c2-c7, so1 incl. --strict-owner, g1 alias into owning global
   then loop, g2 alias into owning local; the session's heap_array_alias_* tests).
6. Loop place: no vacuity (false `check` reported in d1-d5, d7, d11 nested, d13, d14, d16, cxx_d1; stale values not kept
   d19, d20b, d21, d15; free in loop d8, e11; slot given away d10; leak e10; flags e4, e5). Completeness: issues 1, 2.
7. `flag_follows`: only an extra invariant is dropped (lower.cpp:28347, :28634).
8. Neutrality reproduced (8,188 identical); per-unit limit: issue 2.
9. Lint H1L: no older G rule loosened (one line replaced by a hook that runs only after `view_problem` refuses); G1/G2
   rebuild the whole view; the loop-place rule dispatched only for a block with a loop-place ghost; no inhale / assume /
   axiom / domain rule touched; borrow fix dispatch tight; 1,689 lint tests OK; 47 probe files lint clean. Notes 7, 8.
10. Tests: issues 5, 6, 9; first run: no negative test verified.

## Reproduced / not determined
Reproduced: src and check.sh identical to H1a; ninja -n no edge; self-test 4162/751/0; regeneration identity; lint
tests; F3 (with b9b's nuance). Not determined: F4 for a local owner (needs a VIR case); lint baseline not rerun;
mutation evidence unfinished during the round; heap_array_consume_then_free.c one vs b9b's two invalid-free; C++ only
8 probes; rejection proof read, not rerun; the rewritten merge sort and borrow tests not audited.
