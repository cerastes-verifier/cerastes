# edg-backend report 2 (M4.5e1f session 1, the first half of Part A's proof)

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1.  Times UTC, 2026-12-27.

## Snapshot a1 and its build
`S/tools/snap.sh a1 src/vir src/viper/emit.cpp tests` (snap.sh now takes paths): refs/tmp/e1f-s1-a1 = 4d9d16019c88 on
207d71e43d (Commit R); selftest*, scripts/, doc/ at HEAD.  S/a1-wt, S/frozen/a1 (ready 00:03:41Z, SHA256SUMS), 30
compiler warnings as the base build, all in third_party.

## Regeneration (S/a1/vpr) and T-U
regen -j 4: 17326 programs, 0 missing, 1265 s.  `unleast.py S/a1/vpr S/base/vpr --list S/a1/v-a.txt` (S/a1/unleast.log):
17222 programs in both trees: identical 17202, restored byte for byte (map included) 20, failed 0.  Only in a1: 104
programs (the new tests).  Only in base: 4 (range_call_reads_two_atoms_pin.c, range_call_reads_unequal_pin.c).

## V-A against T-K (S/edg-backend/va.py, S/a1/va.log)
V-A = 20 files (S/a1/v-a.txt), all among keepers.txt's 132 marked and its 28 expected.  The 8 expected that do not
change: const_array_lend_nonmain_noreturn_wrong.c and const_array_lend_noreturn_share_wrong.c (4 files: the lent base
is a read-only block, item 3 keeps the first slot); the two removed pins (4 files).
New programs: 94 hold a statement, and unleast accounts for every line of each (no refusal); 10 hold none:
call_keeps_owned_result.c and its pin (394: no range lend), range_const_array_after_keep_pin.c and
range_loop_after_keep_pin.c (session 2's), range_least_write_through.c (an owned lend only).

## Rejection corpus
S/a1/rejections.txt = S/base/rejections.txt byte for byte (6402 runs, 8954 lines: tag and line).  Raw texts:
`S/tools/cmprej.sh base a1`: 6402 compared, 0 differ (S/a1/cmprej.log).  cmprej.sh now compares the first line (the
command) by its arguments, since the binary's path differs by construction.

## Edits in W (uncommitted, mine)
- scripts/check.sh: VIR_CASES_MIN 5497 -> 5541 (il-analyst-T's measured count; VIR_REJECTIONS_MIN unchanged at 1717).
  No other floor of check.sh counts tests.  Not yet measured by me: a2's self-test run does.
- internal/encoding.md: the amounts of a read range (record 0081 items 1 to 3 as built), the sum-form sentence on
  question 238, the closing sentence on its pin, and the array-leaf sentence near line 1420.  Order D not described.

## Not run
Silicon (none of mine); the self-test and its lint, the corpus lint, the static stages, the docs build,
--check-headers and the final trial merge on the whole tree: snapshot a2, on your word.
