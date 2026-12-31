# counsel (Opus), S15 session 7, call 2: before Commit 11L and the close. **Proceed after the changes** (11L: not yet, item 1)
**Soundness first:** I found no wrong program that verifies and nothing that is the owner's to decide. S = W/build/s15/s7.

## 1. Commit 11L
1. **Blocking: your condition "all rc=0" has already failed.** `lintsuites3`, `test_lint_viper` shard 9/24: rc=1, `PartESrangeTests.test_only_the_range_atoms_sites_read_the_unit_table` (test_lint_viper.py:20436). At 00:18Z 21 of 48 shards were done, the other 20 green.
   By reading, the lint is not at fault: the test depends on order. It resets `_SCALAR_ARRAY_COUNTS` but not `_ELEM_ARRAYS`, which `range_lens_members` reads too (lint_viper.py:16137, 16070). In shard 9 of 24 the test just before it is
   `PartEMixedUnitTests.test_a_nested_by_value_array_member_keeps_its_own_count_beside_an_allocation_with_an_array_leaf`, which leaves `{((0,), (1,)): (2, 3, "int")}` there (it asserts so, line 21752): exactly the pair this test wants refused.
   11L's diff touches none of these. `run_selftests.py` runs a class (or a share of one) in a process of its own, so this pair cannot meet in the full check. Two short runs, not made by me, confirm it:
   (a) `python3 S/lint-wt/scripts/test_lint_viper.py PartESrangeTests`: expected green; (b) the old lint, `python3 S/w4-wt/scripts/test_lint_viper.py PartEMixedUnitTests.<that test> PartESrangeTests.<this test>`: expected red.
   **11L may land when** (a) is green, (b) is red and the other 47 shards are rc=0. If (a) is red or (b) is green, stop: my reading is wrong. Any other red shard needs its own cause.
   Do not edit the test now (the files would no longer be the tested ones). One line in m4.8.md (the test should save `_ELEM_ARRAYS` too) and one in `tools/README` (`shard.py` mixes classes, `run_selftests.py` does not).
2. **The re-read of the second repair: met by this call, with a deviation to list.** Plan §5 gives every re-read to a fresh `soundness-auditor` (Opus); this one was read by you and by me. I read the whole diff lint-v2 -> W (both tools, both tests) against `fix_no3.py`. It differs in three places:
   the entry's nearest share row also needs asserts alone between and `p < w` (stricter); check (a) is an `elif`, so an unnamed amount whose cell still has a share row is judged by the row rules instead of refused at once (equal or stricter, by reading); the messages.
   F2's narrowing opens only the stated limit (two atoms, same guard; m4.8.md). `W/scripts` equals `lint-wt/scripts`. The raw outputs agree with the report: 477 and 522 mutants, 0 unrefused; 0 of 522 and 0 of 207 texts flagged.
   Your brief leaves out: 20 of the audit's 311 texts and 8 of 266 others are still flagged, all but one (a wrong program) older alarms by the reports of WL, WL2 and lint-owner-2. See item 5.

## 2. The closing texts
3. **Should fix, status.md:** (a) `@SUITES@` must name the red shard and its cause; handoff §7 ("the lint's suites") the same in a clause. (b) "`counsel` once" is now twice. (c) Deviations to add: the suites ran through `shard.py`, not `run_selftests.py` (plan §6); item 2's re-read.
4. **Should fix, status.md, "What stays refused or unanswered":** it cites the Memory page for all, but the page (memory.adoc 2393 to 2405) names only the walking pointer and heap-to-local. `c = cur()` and two objects from calls, both exit 3 on right programs, are in m8.md alone. Record 0078's
   "Limits: the page's list; m8.md" is true as it stands. Best: one sentence on the page in Commit 12, with the doc build and doc lints run again; otherwise cite m8.md alone for these two.
5. **Should fix, m4.8.md, "Right texts refused, older":** two kinds from Audit WL are missing: a loop's `owns(*c)` where `c = b->it` came with `owns(*b->it)` over a `const` array member (`g_S_tag.c`, `g_I_tag.c`), and `ensures owns_block(r) && r->tag[0] == ..` (`g811_curr_w.c` and its kind).
   Both are ordinary user code, and a test of either turns `check.sh` red. Keep one program of each in `internal/pending/s15/s7/` before the cleanup deletes `test-mutator/`.
6. **Should fix, record 0078 "As built" and status.md, "three that another row states again":** for the entry's marked row that holds only where an array place names the object. For `c = make()` no other row stands; by reading, Silicon's own check of the invariant at the entry refuses it (exit 3, fail closed). Say "or Silicon's check of the invariant".
7. **The cut of s15.md: one open item has no other home:** `cerastes_old(O.arr[1])` over a `const` structure's member array is the front end's internal error #2656 (exit 3), not reduced, not in `edg_bugs/`. Put it in m8.md. Audit J's owed test, which the cut also drops, was built (`f41651cd1b`).
   The pointer `git show d8ee4f9172:internal/notes/s15.md` is right.
8. **Notes.** Handoff: 40,471 bytes before the hashes go in (HEAD: 40,169), against "40 KB": take a line out. The sweep of `guard.c` and `array_made.c` has a script (`t2/sweep4.sh`) but no log that I found; only the reports say "0 stopped". The programs of Audit W (`audit-w/`), WL and the 89 of test-mutator are not in
   `internal/pending/s15/s7/`; session 6 kept its own as an archive: do the same before the cleanup. `@CLEAN@` must cover five worktrees of ours (base, old, w4, lint, cut-c11) and `refs/tmp/s15-s7-w4`.

## 3. The plan's acceptance (§7)
Commit 11: met; its `src/` and `doc/` equal w4's, the two pins are retired by §2's rule, no emitted `inhale` or `assume` was added. 11L: open until item 1. Commit 12: met with items 3 to 7. Said already, rightly: one proof for two, the 172 groups not sorted, the full check owed. Unsaid: items 3 and 4.

## Checked
Sources: both diffs, plan §2 and §4 to §7, record line 154, all reports, the raw outputs of the proof, the lint, the 207 texts and your 18 + 8 runs (4 right and 10 wrong as the texts say), Commit 11's message (no trailer). To list the test order I imported the test module; no test was run. From reports, unverified: the self-test counts, Audit W's outcomes, the sweep of the last two files.
## Needs
Runs (a) and (b), and the 27 shards that were open at 00:18Z.
