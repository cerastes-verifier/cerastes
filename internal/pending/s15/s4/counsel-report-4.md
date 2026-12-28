# counsel report 4 (S15 session 4, before the closing commit)
**Proceed after the changes.** 3 questions answered, none sent back. No soundness finding, nothing blocking. 1 to 10 should fix; 11 to 14 are notes.

**Q1. Wrong, too strong, or missing**
1. **Question 1540, handoff passages:** Part P "changes nothing else that exists" is false. Two refusals also change their text (`const_array_reject_struct_member_init.c`, `const_stat_struct_reject_static_init.c`; tag and line kept: Audit P, should-fix 3). Say so; the status entry's "Proofs" omits them too.
2. **1540 (a), in `questions.md`, the passages and the branch:** "a must-fail twin (its `main` gets one line more, `CERASTES_CHECK(*gp == 5)`)" reads as the twin's line, and that check holds. In `q1540/` the positive has `== 5`, the twin `== 6`. Write: "the positive's `main` gets `CERASTES_CHECK(*gp == 5)`; the twin checks `== 6` and fails".
3. **Not said: the last lint fixes had no second reader.** `c163df4f3b` (SF1, SF2) and SF3 to SF5 on the branch were made after Audit PL; only the author's tests and the suites cover them. "Their points are closed" needs that sentence, in the status entry and the README.
4. **Not said: the self-test floors were not raised.** Part S adds 9 cases and 11 refusals (`789d35db1d`), but `scripts/check.sh:210-211` still says 5938 and 1895, as does `2857ea54c9`. Earlier commits raised them (`a992af8200`). Fails to notice a loss of those cases; name it as owed, do not touch the tree under check.
5. **A finding that is only on the branch:** the base's exit 3 on a correct program (`gp = p; return h();`, `programs/tp_g.c`) is in the branch's `m8.md` alone. With (b) it is deleted. Put it into `s15`'s `m8.md` now.
6. Status: "three failed first" reads as three tests; the log says three shards. `counsel`: this is the fourth call.
7. Status, "Not run": add `run_contracts.py` level 2. g++ refused all 13 Part S programs that have a body as written ("must be const"); only scratch copies with `const` parameters ran (test-mutator-c, report 1).

**Q2. No.** No sentence on `s15` or the branch says that he answered 1540, and the status entry tells the stopped edit as the log does. Nearest: the headers in `q1540/` say "lifted; question 1540". They are drafts outside `tests/`; right only after (a).

**Q3. Session 5: yes, after 8 and 9. Landing Part P: not yet, 10.**
8. **`internal/notes/s15.md:102` sends session 5 to `gp_lend` in `lower.cpp`, which `s15` does not have** (branch only). Write "if Part P has landed". The same for `edges.py` and `fuzz.py` in the passages: they generate pointers to read-only objects, which `s15` refuses, and they expect binaries and directories that the cleanup removed. Say what to rebuild.
9. `shard.py` is said to be kept in `pending/s15/s4/tools`; it is on the branch only. Add it to `s15`.
10. **README of Part P, landing (a), lacks:** remove record 0078's new last paragraph ("NOT in this branch's history"); close 1540 in `questions.md` and handoff section 8; `plan.md` row 8; in `as-built-7.md` drop the "SCRATCH DRAFT" header and replace "this commit" by the hash; fill or drop the `@@` in `questions.md`. **(b) lacks:** what `s15` says of Part P as a rule (record 0078 item 11 and its parts line, `s15.md`, `m4.8.md`), and 1542 to 1544 falling away.
11. Note: "about an hour" to land has no source. The log shows 24 min for one proof and 20 for the suites; the build, the merge and a possible re-read come on top. Write "an estimate, not measured", or drop it.
12. Note, README: "All tests of the part (276 runs ...)" also counts 32 older pins and one test of Part S.
13. Note, 1541: "asked 23:52, no answer in 15 minutes" does not fit the log (asked 04:49Z, timer 05:04Z, so 23:49). Correct the one that is wrong.
14. Note: on `s15` three `Pins:` lines still send forms that 1541 or item 11 leaves to M8 to "Part P (session 4)"; the branch has the new words. They can wait for session 5.

**Checked:** the diff, passages, README, `q1540/`, state log and reports; commits and branch: no `expect:` line changed, only the three named files differ among existing tests, no Claude trailer, no `AGENTS.md` or `.codex/`; `refs/tmp/s15-s4-*` gone, session directory 980 KB, disk 206 GB; the branch merges with `2857ea54c9` without a conflict (before your closing documents). 59 tests, 92 texts, 212 runs, 700 programs, two Fable calls: as the reports and the log say.
**From the log only:** 3,442 and 221 (`suites-head.log` holds no counts now), p5's comparison, the cleanup's 22 GB and fourteen worktrees.
**Needs:** the owner's word on 1540; the joint check's result.
