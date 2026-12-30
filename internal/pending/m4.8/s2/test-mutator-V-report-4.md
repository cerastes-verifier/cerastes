# test-mutator-V, instance 4 (M4.8 session 2): report

## Verdict
Items 1, 3, 4 done. Item 2 done for one of the two files; **the second is NOT renamed**: its premise does not hold (decide).
No `expect:` line changed. Nothing committed. The `git mv` is staged (rename only); all content edits are unstaged.

## 1. moved_read_wrong
- Loop now three iterations (`i <= 3`, `3 - i`, `i < 3`): `q` ends at `r`, x = 3. `expect: postcondition @ L39` holds in both modes.
- The partner `tests/memory/heap_struct_array_member_moved_read.c` got the same three lines, so the pair differs in `r->v[0]` only. Its header stays true.
- Line 5 of both notes the correction.
- Native (gcc c23, g++ c++20, -fsanitize=address,undefined; S/v4/*_main.c): partner prints 2, wrong prints 3.
- `..._moved_read_false_alarm.c` (not in my list, untouched) keeps four iterations: it now differs from the partner in the count too. Its header stays true.

## 2. The two "right programs"
- Renamed, header corrected: `negative/owning_field_global_main_alias_store_leak_false_alarm.c` (by name verifies: owning_field_global_main.c). No `twin:` line or other test named the old file.
- NOT renamed: `negative/owning_field_global_pointer_main_alias_leak_wrong.c`. "The same store by name verifies" is false for it.
  `gp = &g;` by name is `permission` ("owning `gp` receives a pointer that is not the start of a block the function holds"), c23 and c++20
  (probes S/v4/probe/byname.c, gpname.c). It breaks memory.adoc's value rule at `*pp = &g`, which the alias store does not check.
  Only the other store is strict: `*pp = &g;` then `g.data = malloc` by name verifies (dataname.c). Line 4 now says both things; same line count.
  Recommendation: keep the name. If you still want `_false_alarm`, the header cannot say "the program is right".
- The other 18 must-fail files of the three commits (read, not rerun except as in 3): none is right and not called a false alarm.
  16 wrong programs or annotations, 2 named false alarms (inv_read, moved_read). Three of the 16 are wrong only by a cerastes rule,
  not by C at run time: heap_handback_kept_leak (ownership not handed back), and the two `past_end` files (0059 item 10; value rule).

## 3. Runs
- run_tests.py -j 1 on the four touched files: 16 passed, 0 failed (both modes, native-ok of the partner).
- The 11 files of item 4 with `--vpr-dir S/v4/vpr`: 22 passed, 0 failed.
- `--check-headers`: 16805 of 16805 ok, 0 orphan golden files.

## 4. Owed mutants (run here, finished; nothing sent to clang4)
`--count-only`: 49 mutants of the six covering classes (67 with all classes). 11 test files, HEAD's build, `--new-vs s1/base/vpr`.
State: `cat build/m4.8/s2/v4/owed.md`; `tail build/m4.8/s2/v4/mut.log` (`exit 0`). Strengthening classes: `v4/str.owed.md`, `v4/str.log`.
- Covering: 45 valid, 4 invalid (conjunct-dropped, no verdict), 21 unkilled groups, **6 NEW**, 15 old.
- Strengthening (18 mutants, extra): 11 groups with a survivor, all unexplained (4 of an old shape), on the same rows; kills there cover nothing.

The 6 new groups (reasons BY READING ONLY; no hand mutant and no twin was run):
1. `clause-dropped invariant`, `n + 2147483600 > 0` (cell_ and heap_array_loop_later_clause_overflow_wrong): the user's own clause row. The test's
   error is the range check of computing it, so dropping the clause keeps the error. Every user clause is emitted by this row; not new emission.
2-5. heap_handback_kept_leak_wrong, the `keep != 0 ==> ...` rows of the return: token, `offset_of == 0`, `.lv` write, field permissions. The test
   never fails under `keep != 0`. A twin that frees `p` there would exercise the token row; the other three are then behind it (same category and
   line: shadowed), and `offset_of == 0` cannot fail for a parameter that is never assigned.
6. the same test, `conjunct-dropped` of the leak row's `forperm` (last conjunct, `offset_of(p) == 0 && t == tok(p)`): without it every token is
   exempt where `keep != 0`, and the test leaks only where `keep == 0`. **This one is a real gap, a twin closes it**: the same function that also
   loses a second block under `keep != 0` (`leak`). Not written: a new file is outside my list.

## 5. Two twins (orchestrator's follow-up, 18:24Z to 18:35Z)
Both in tests/memory/negative/, twin of tests/memory/heap_handback_kept.c, pre-registered and as pre-registered at the first run, both modes (6 passed, 0 failed with the leak test):
- heap_handback_kept_second_leak_wrong.c: `leak @ L19` (closing brace).
- heap_handback_kept_freed_wrong.c: `permission @ L15` (closing brace).

Hand mutants (S/v4b/spec.py, hand.out), c23 and c++20 the same:
- second_leak, leak row without `offset_of(p) == 0 && t == tok(p)`: NOTICED (verifies).
- freed, the handback TOKEN row alone dropped: UNNOTICED (the later handback rows report the same `permission@L15`).
- freed, the rows that need the block's permission dropped together (token, `.lv` write, field permissions, `d_int`, range): NOTICED (error lost).

viper_mutate.py --owed over the three (S/v4b/cov.owed.md): 24 valid, 3 invalid. Of the 6 groups:
- CLOSED: the leak row's forperm conjunct (killed by second_leak).
- CLOSED by the shadowed-pair hand drop only (record 0067 item 16), single drops still survive: handback token, `.lv` write, field permissions.
- Reason, not closed by a run: handback `offset_of == 0` cannot fail for a parameter that is never assigned and whose `requires` gives it.
- Not in this set, unchanged: the user's clause row of the two later-clause overflow tests (reason in section 4).
No NEW group beyond those (the other 2 unkilled are old shapes). Strengthening classes (str.owed.md): 6 groups with a survivor, guard-true on the same handback rows, 2 of an old shape; kills there cover nothing.

lint_viper over S/v4b/vpr: 6 files clean. --check-headers: 16807 of 16807 ok. One verifier run of mine at a time; I waited at 29 java processes
(S19, S21) and ran once the count was under 20. Both new files are untracked, not staged.
