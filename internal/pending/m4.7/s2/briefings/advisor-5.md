# Advisor call 5 (M4.7 session 2): the checkpoint before Commit 2 (Part X)

Session: M4.7 session 2. Kind of call: the plan's checkpoint "before Commit 2". W = /home/mborland/Documents/cerastes/cerastes/
.claude/worktrees/m4.7, S = $W/build/m4.7/s2. Plan §4 Part X, §9, §10; record 0076 item 8, Consequences, "Not built"; the amended
0041, 0045, 0052, 0054; your reports 1 (gates), 2, 4. State log: $S/orchestrator-state.md. Report: $S/advisor-report-5.md as well as
handing it back. It blocks the commit: short, findings first.

**The commit object:** refs/tmp/m4.7-s2-c2 (message $S/msg-2.txt), parent bd865404 (Commit 1). Its `src/` is snapshot x3's (audited and
tested), byte for byte; plus the lint's last rule with its tests, the test files corrected or added since, and documents (record 0076's
Consequences, `encoding.md`'s paragraph "`static` locals on a method without a body" is mine).
**Still running:** the FULL mutation lane over Part X's 98 must-fail tests (record 0067 item 10; $S/briefings/test-mutator-e.md): its
twins, if any, are added to the object before it lands; its report is $S/test-mutator-e-report-1.md when it exists. Say what of it would
have to come back to you.

**Evidence on disk:**
- Audit X round 1 ($S/auditor-report-3.md: W1), your report 4's rule built, round 2 ($S/auditor-report-4.md: no new wrong program in
  about 100 probes; issues 1, 2, 3, 5 fixed), the re-read of the last fixes ($S/auditor-report-5.md): PASS, nothing blocking (78 probes); its one should-fix test written (`static_local_ext_loaded_other_type_handed_out*`); one older hole (an `enum` local against its compatible integer type, the base too) goes to the owner with 726.
- The five changes of your report 4: (1) the allow-list (C), the loaded place; (2) `reads` and `live` count, one helper with `cov_of`;
  (3) `cov_of` holds the restriction, `check.cpp` recomputes; (4) the dispatcher as Commit 1 has it: Commit 1's fnptr Viper byte-identical
  ($S/il-analyst-d-report-3.md); (5) the tests: $S/test-mutator-d-report-1.md to -5.md.
- The advisor's two forms on x1 (the build before the rule): the two `reads` programs VERIFIED wrongly there, the three `owns` forms
  through a load were errors; the new build refuses all five ($S/edg-backend-c-report-3.md).
- The proofs on x3 against the base: 12,694 existing files identical, the 2 that differ are 725's test in both modes; the rejection corpus: only the listed flips; the self-test 4,857 + 1,474, 0 problems ($S/x3/).
- The frozen run on x3: 722 passed, 8 failed in 4 files: one pair with a faulty program, one pair that gets no verdict in 300 s on Commit 1 too (split into three); every corrected or new file since then rerun singly on frozen/x3, both modes, 0 differences ($S/test-mutator-d-report-5.md). On x2: 1227 passed, 16 failed in 8 files: 7 faulty test programs (question 160, listed), one a real
  over-rejection, fixed (record 0045 item 5's pair row).
- Added after round 2, each audited in the re-read: the amount lent at a call that keeps an object leaves out the caller's own share of
  each held `static` local (without it every `obj_delete(p)` beside an escaped `static` counter was a false error); 0045's pair row not
  drawn for a site rooted at a `static` local on a method without a body.
- The lint: 2,623 + 109 + 121 unit tests ($S/lint-owner-d-report-1.md); the final lint over x3's self-test output and Part X's regenerated tests is running ($S/c2/st-lint.log, tests-lint.log); its limits are stated in its docstrings and the notes.
- `expect:` lines: `owning_field_cover_fresh_leak.c` (725, the owner's (a)); five pins of Commit 1 opened by the part, as listed in
  $S/msg-2.txt; none else.
- The owner was told of `init_state(&st)`'s price in the session (no answer needed; none came), and of the refusal's reach by type (he
  answered: follow the recommendation).
**What I want checked:** (i) evidence that does not carry its claim; (ii) the records' text against the build (item 8 above all);
(iii) the message; (iv) your gates of report 1, Q2: hour 6.6, no compaction.
**Then:** the full check on the box (S11's own full check runs there since 05:38Z: ours waits for its end), the close.
