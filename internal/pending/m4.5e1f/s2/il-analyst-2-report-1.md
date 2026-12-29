# il-analyst-2 report 1: Part P, final code (2026-12-29, 04:22Z to 04:52Z)

## State: CODE FINAL
src/vir/lower.cpp unchanged since 04:39Z (both of the orchestrator's later changes are in). Only self-test files changed after it.
No change to src/vir/lowered.h or src/viper/emit.cpp.

## Files
- src/vir/lower.cpp
- src/viper/selftest_cases116.inc (new, `git add -N`), selftest.cpp (include + `define_looplst_cases()`)
- src/viper/selftest_cases38.inc (flip e1e2f_mploop_keep_entry), selftest_cases43.inc (flip e2c3b3_loop_keep_entry_fail),
  selftest_cases108.inc (least_copy_loop_body and its smoke twin: 2 -> 4 statements)

## The code
- `loop_range_least`: per admitted read range place, per leaf: [kb__n :=]*, least(v), least(d),
  `kr_<i>__<loop> := (g && n > 0 && lm < amt) ? lm : amt` (lm = min of the two locals), `if (g) { assert none < kr }`; before the
  loop's array and range entry rows; `RangePlace::amount` rewritten in one spot after all of them.
- `kb__n`: a base that is no local; a count that is no local and no positive literal (a literal 0 too); an offset that is no local or literal.
  Bound unconditionally, also for a guarded atom (lowered operators are total: no Viper `\` or `%`, `c_div` is a domain function).
- One counter: `lm__<n>` is the method's. `kb__` has its own counter. No `t__` renumbered.
- `range_row_amount` is the base's text. No internal-error path of its own: the printer refuses a statement not in item 1's form.
- Time rule `loop_keeps_first(field, harrs)` (with `atom_chunks`): read-only block of the field held; or 2+ read atoms (one line, `two_reads`);
  or a read range atom beside a heap array part; or 3+ chunks (requires leaves + heap parts).
- Heap part (literal count, admitted): `kv := (none < lm) ? lm : perm(first)`, same for kd. Whole block: first slot.

## Proof run
- Build (-Werror as CMake has it): exit 0. scripts/format.sh --check: exit 0.
- Self-test: 6197 lowering cases, 2005 rejection cases, 0 problems (base: 6165; +32 `looplst_*`).
- Files compared with S/base/st (.vpr): differ only e1e2f_mploop_keep_body, e1e2f_mploop_keep_entry, e2c3b3_loop_keep_entry_fail,
  mb_range_lit_consume, least_copy_loop_body, least_copy_loop_body_smoke (all: keeping call + loop). The `two_reads` cases are the base's text.
  Comparison was made at 04:39Z, before the 32 new cases were added.
- `_today` cases and looplst_no_keeping_call: no `kr_`, no `inhale`. Not compared with a base binary's text (the base has no such cases).
- Silicon (S/il-analyst/f/sil, 38 files, 2 at once, 300 s limit): all done in 2 to 7 s each. 19 verify with 0 errors, 19 fail as expected:
  13 smoke probes report the false check; flips: one `permission` each at the return (lines 77, 82); e1e2f_mploop_keep_body and
  mb_range_lit_consume 2 `permission` each at the body end; wrong_check: `check`; heap_part_given: `permission` at the loop (100).
- Not run: the lint, scripts/run_tests.py, corpus regeneration, rejection-text comparison.

## Notes
- looplst_before_call keeps a share of a `char`, not an `int`: a `reads(*c)` int beside the range is two read atoms (rule b).
- Heap part that is the array part of a `requires` atom reached through a load is counted twice (atom leaf + heap part): keeps today's text
  more often than needed (fail closed). Found by reading, not probed.
- Floors (edg-backend): self-test lowering cases 6165 -> 6197; rejections unchanged.
- Probe S/il-analyst/f/gd.c (guarded count `n / m`, literal count 0) verified on the build before the last time-rule change.
- Counsel calls: 0. No process left running. Twice I typed `cd` (own worktree root, `/`), against the briefing; nothing was re-homed outside W.

## Addendum 04:52Z: last narrowing of clause (c)
`read_ranges` now also counts a `reads` atom with an array part of the field (chunks held beyond its cells). CODE FINAL.
New case looplst_heap_part_beside_parts_today (today's text; Silicon verifies, 5 s). Build 0, format 0; self-test 6198 lowering
+ 2005 rejection cases, 0 problems (floor +33 over 6165). Against S/orch/st-p2: only `looplst_*` files are new, none differs or is gone.
