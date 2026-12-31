# Audit R, round 2: r3 to r4 (record 0087 item 7). Build r4 against r2 and base

**Verdict: PASS on soundness (no false claim verified on r4), BLOCK on B1: a right program that the base verifies ends in exit 3.** B1 is r2's (round 1 missed it) and r4 keeps it. One condition repairs it; not built.
Programs progs/, logs logs/<name>.c23.<build>.{log,local}.

## Blocking
**B1. A user's atom behind a marked one reads ghosts that are not assigned yet.** lower.cpp:38258-38261 (`wait_for_owner`) marks only atoms that read through the moved owner. Let A = `w == NULL || w->n != 0 || owns_block(t)` (marked) and B = `t->peek == NULL || owns_block(t->peek)`. B reads A's cells and is not marked, so its ghosts and temporaries are computed first, from A's `epb_`/`eob_`, which are assigned later (emitted Viper: lines 225-233 and 278-279).

| Program | base | r2 | r4 |
|---|---|---|---|
| d02_st_val_ok, d02_st_ok (right; `*peek` has an owning member) | verified | exit 3 | **exit 3** and a false `permission` |
| d05_st_body_ok (right; the body writes) | verified | exit 3 | stopped by me, not measured |
| d07_glob_ok (right; a global owner, no `&`) | verified | not run | **exit 3** and a false `permission` |
| d01_int_freed (wrong; `int *peek`) | exit 1 | not run | exit 3 "cerastes bug" beside the right error |
| d04_plain_st_ok (control: A unguarded) | verified | verified | verified |

It fails closed: an unassigned ghost is arbitrary, so the path with the right value is always checked.
*Repair:* mark **every** user's atom behind the moved site (drop the `site_reads_through` test at 38258-38259). Evidence: d02_st_val_ok's Viper with B's (and its member's) ghosts and temporaries moved by hand behind the earlier sites' rows verifies (219 s; emit/d02_moved.vpr). Tests to add: d02_st_val_ok, d01_int_freed, a17 below.

## Should fix (same repair, by reading)
**S1 is not closed for a plain copy.** a17_copy_t_freed: `u = w`, `w` freed, one atom reads `w->n`, the second (`owns_block(t)`) reads `u->n`. Base exit 1 mapped; r4 exit 3, the only mapped error is a leak at the end.

## The questions
1. **Marks.** No false claim verifies: 79 programs of round 1 (m0*, s0*, e*, o0*, o13*, o14*) and mine: two moved owners (a13_*_freed), nested loops (a12_*_freed), F5 and item 7 in one loop, both orders (c01_*). By reading: `wblock_rows` emits every site's held-back part, merged or not, so a marked atom always gets its ghosts and rows; the owner's site is in front of it, and later rotations only move owners' sites forward. Marks move assignments and assertions, never drop one; no inhale, assume or axiom is added.
2. **S1.** e02, e10, e15, s06, e04, e12: exit 1, mapped, no exit 3; e02, e10, s06 in C++20 too. e03 also is exit 1 now. Right twins e02_ok, e11_null_ok, c01_f5_two_ok, _rev_ok, _alias_ok verify.
3. **Texts.** Both are true for every atom that gets them. The new half sentence does not help where a *later* `owns` atom gives the cell (note only).
4. **Alias by type.** Only the order changes. False claims, all exit 1: two owners of one type (two_alias_freed, a13_alias_*), alias to neither (b04_neither_freed, _late), of a global (a04_glob_freed), of a leaf (b05_*_freed), `***` (a08), one block twice (a06), freed in the body (a05). Right: b04_neither_ok (base, r2, r4 verified), b05_leaf_alias_ok, b05_gleaf_alias_ok, two_alias_second_ok, a10_alias_ok (base refuses it) verify. No right program found that r4 loses against r2. Limit: the loop must name the owner; where it reads only `*pw`, the owner is not carried and the claim is refused, on the base too (a16_unnamed_ok). The record's "What is lost" and memory.adoc:2856 still name `(*pw)->peek` as lost: correct them.
5. **Anything else:** no. Comments, and two self-test cases with exact expectations.

## Notes
Exit 3 as on r2: m01, m02, m03_rng, m03_rngfreed, e01, e07, e08 (round 1, N1).

## Not run, not determined
- Not measured: an alias that the loop changes (a03_chg_drop, a03_chg_dangle: 600 s limit; b04_neither_chg: Silicon killed by a signal on the lane). By reading, the back edge has the same rows.
- Not run: the repair as a build, a regeneration, the self-test, mutants, the lint on r4, r4's test list (the orchestrator's run), a04_glob_ok, a07, a08_ppp_ok, a13_two_ok, a13_cross_ok, a12_nest_both_ok; a12_nest_inner_late I stopped after its three mapped errors.
