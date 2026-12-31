# il-analyst-O2, report 2: Part 3 (F5, record 0087 item 4), PAUSED for the next session

Paths: W = .claude/worktrees/s21, S = W/build/s21/s1, D = S/il-analyst-O2. Stopped on the orchestrator's word
(2026-12-30, about 02:00 local): no new part after a compaction. Nothing is committed.

## What is built, and where
S/part3-paused/part3-lower.patch, on snapshot p2 (refs/tmp/s21-s1-p2). Applies on p2 (checked with a temporary index).
Its changed lines in both files are identical to those in S/part3-paused/src-at-stop.patch; nothing of mine differs.
- src/vir/lower.cpp (+50 -3):
  - `site_written_through`: a user's site of the shape `Deref(MemberAddr(Local v))`, v `owning` and address-taken.
  - `order_written_through_sites` (after `owner_loop_sites`): v's own synthetic site is moved before the first such
    site, and its atom goes into `written_through_atoms_`. No other loop's order changes.
  - `WBlock::written_through`: v's site gets places whether or not `block_cells_read` finds a reader, and no
    `wef_`/`wea_` flag (flags_kept_entry, flags_kept_row).
  - The closure's replacement (item 4) and the deferral of the user's site (item 5) needed no code: `named_through`
    drops v's closure, and `wblock_dependent` already waits behind an address-taken owner's own site.
- src/viper/selftest_cases123.inc (+136): 6 `lown_taken_` cases (replace, kept, unset, freed, double_free, leak).
They need il-analyst-V's check.cpp (in src-at-stop.patch): p2's checker refuses the shape.

## Measured
| what | where | result |
|---|---|---|
| build, format.sh --check | frozen S/frozen/q1 | conforms |
| VIR self-test | D/st4, D/st4.log | 6251 lowering, 2018 rejection, 0 problems (V's cases as they then stood) |
| whole corpus Viper, q1 | D/cmp-q1-c2-regen.txt, D/cmp-q1-base.txt | 19961 programs; against S/c2-regen/vpr only the 3 Part 2 pins' 6 .vpr + 4 maps differ, 36 new (9 Part 1 tests). So Part 3 changes no existing program. Run with V's check.cpp of 00:22, which V edited again at 00:42 |
| `(*pv)->data` and the alias pin | D/emit/p2 vs D/emit/q1x | Viper identical to p2's, both modes: present outcomes kept (the pin's five lines by identity, not by a run) |
| F5 Viper against O's prototype | D/emit/q vs S/il-analyst-O/lane/*ghost* | f5_pos, f5_pos_data identical but for comments |

Lane, F=q1, both modes (D/res5, outputs D/laneout):
| program | outcome | seconds |
|---|---|---|
| f5_pos | verified | 205, 216 |
| f5_pos_data | verified | 277, 296 (limit 300) |
| f5_dfree | invalid-free@23 | 199, 216 |
| f5_dfree_v | invalid-free@26 | 109, 116 |
| f5_leak_data | leak@29 | 182, 185 |
| f5_leak_pv | leak@24 | 97, 101 |
| f5_stale | uninitialized@34, check@35 | 206, 229 |
The positives are near the 300 s limit on a box with load about 18; O measured the same Viper at 82 and 123 s.
Tests of them belong in the long tier, with short twins (question 285).

Emission only (D/p3/*.c, written by D/p3/gen.py; D/emit/p3):
- `owns_block(v->data)` written twice: exit 2 "of the same place twice", with or without the address taken.
- Accepted and emitted, no verdict: held_ok/_leak/_unset/_dfree, calloc_to_malloc, freed_before, dangling_before,
  alias_spelling, callee_pv/_dfree, two_owners_ok/_leak, two_members_one/_other_freed/_other_freed_plain/_both.

## Cut or not run: all "not measured"
- res5: f5_uaf, f5_uaf_data, the alias pin (6 runs; stopped with S/tools/stopours.sh, matched on D/).
- res6 (the p3 probes), res7 (noorder), res8 (flag), res9 (deep): none started (batch2.sh stopped while waiting).
- Silicon on the 6 lown_taken_ .vpr (D/st4). THEIR EXPECT LINES ARE UNVERIFIED: 4 verified; double_free 4 rows of
  invalid-free at the second call (the map's rows are there); leak at the body's end.
- check.sh, run_tests.py: not run.

## FINDING: data pointing to a structure with `owning` members is refused (exit 2)
`owns_block(v->data)` with `struct leaf *data owning`, `leaf { int *x owning; }`, v address-taken: the message is "an
`owns_block` atom of something other than a pointer parameter ...", at the user's line. Without the address taken it is
accepted. Cause: encode.cpp `apply_invariant_closure` (decision 0055 item 7) adds an atom for `v->data->x`; check.cpp's
one-level shape refuses it (gdb at the refusal: Deref(MemberAddr(Deref(MemberAddr(Local v))))). Programs:
D/p3/nested_use.c, nested_free_x.c, nested_replace.c; nx_noown.c (x not owning) is accepted. Fail-closed, but the text
names an atom the user did write.
- A check.cpp variant admitting one level more (D/var/deep, frozen q1dp) makes all three emit; no verdict.
- That variant is NOT a fix: by shape it also admits a user's `v->data->x`, which item 4 refuses. A real one must tell
  the encoder's atom apart (V's and encode.cpp's files).
- Choices: admit it with such a mark; or keep it refused, name it in the record's "Not built", and give it a true
  message. Recommended: decide after res9 shows whether the lowering verifies it.

## Are points 1 and 3 each needed by itself?
NOT MEASURED (res7, res8 not started). Only this is measured: each variant's Viper differs from q1's for all nine F5
programs (D/emit/noorder, D/emit/flag vs D/emit/q; the flag variant has 10 `wef_` lines in each).
By reading, not measured:
- 1: without the order, the user's site loads `v->data` before v's cells are places; a `v` freed before the loop may
  then be exit 3 (advisor's finding 9).
- 3: f5_pos replaces a `calloc`ed block with a `malloc`ed one whose `data` is never set, so a flag would ask for a
  value at the back edge (expected `uninitialized`). D/p3/calloc_to_malloc.c is the same with `n` unset.

## Next step
1. Put part3-lower.patch and V's check.cpp and cases on the next base.
2. Run, 2 jobs: `D/lane.sh D/list7 D/res7 q1no` (noorder), `list8 res8 q1fl` (flag), `list9 res9 q1dp` (deep),
   `list6 res6 q1` (probes); the 6 cut runs of D/list5; lane_silicon.sh on D/st4/lown_taken_*.vpr. Do not use
   D/batch2.sh: it waits for a `DONE` in res5 that will not come. q1, q1no, q1fl, q1dp are on the lane; q1no, q1fl,
   q1dp are measurement variants (D/var), not W's source.
3. Settle the finding; then twins and tests.

## Other
No counsel call. No process of mine runs locally; a lane run cut here ends by its own 300 s limit. D/corpus-o2 and
D/corpus-q1 (large) can go at cleanup.
