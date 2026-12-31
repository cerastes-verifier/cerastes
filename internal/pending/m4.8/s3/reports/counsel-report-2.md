Counsel, call 2: 4 questions, 3 settled (1, 2, 4); 3 answered with (a), and its option (b) sent back as the owner's.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8, S = W/build/m4.8/s3.

1. Is each expectation wrong, and not a lost error?
- Soundness: no soundness content. All three programs are refused; no verdict changes.
- Answer: settled. The three written expectations are wrong; encoding and Silicon are right.
- Why, range_freed: `q == null` returns (vpr 80-88), `assert v_q__1 != null` stands at 89, and nothing assigns q after it, so the row
  at L108 (`guard ==> q != null`) holds. `f_free` at 101 took the token; L114 is the token row. L111 is category `internal` and not
  counted, so the `permission` rows are L108, L114, L117, L123, L129: index 1 = L114.
- owner_freed: the same shape. L247 is q != null, L250 internal, L253 the token row, after `f_free__3(v_q__2)` at 188: index 1.
- order_after: L198 is a bare `assert false`. Silicon gives it a smoke check and ends the path whether it fails or not: the
  continuation is `Success()`, Q is never called (third_party/silicon/src/main/scala/rules/Executor.scala:474-481). The loop is entered
  only on that path (Executor.scala:256 on), so the body, with L313, is never executed. No run could report both.
- A wrong program whose entry row passes while the body's row should fail and does not: not through this effect. If a bare entry row
  is not reported, its path is dead and the loop is unreachable. Where an earlier guard makes the entry row conditional, only its false
  arm ends and the body is checked. `loop_atom_read_order_iteration_freed.c` (wrong) and `.._iteration_false_alarm.c` are written for that
  case, and both PASS in both modes in this check's local logs. They hold the body's row; order_after never could.
- Alternative: treat it as a lost error and stop. The sources give no ground for it.

2. Question 160, or the owner's word?
- Soundness: no soundness content.
- Answer: settled, all three; list them in internal/questions.md and the status entry, order_after on a line of its own.
  - range_freed, owner_freed: index 0U -> 1U. Question 160 word for word (designed reason, another line). The cases are new in
    b8d488d616 and not on main.
  - order_after: `k.fail_only("permission", where, 2U, 0U, "before that atom")`. This is NOT 160's wording, and 498 and its two followers
    (questions.md:1722, :1955) all ADDED errors, "nothing weakened". It is settled as test mechanics because the removed error cannot be
    reported for this program, the count 2U still requires both rows in the map, and the C test above holds the body's row by itself.
    Say in the log that it takes an expected error away, and name it in the message to the owner that question 3 needs anyway.
- Alternative: hold order_after for his word. It protects nothing, since the old line can never be met.

3. The check after the correction
- Soundness: (a) fails closed. (b) is no wrong verdict by itself, but it loosens the gate to main.
- Answer: (a). (b) is the owner's: plan.md:99 and :478-482 (main takes code only when the check is green), and your own S/check/README
  ("A new commit after a red: every part runs again at it").
- For the question to him: the case files are compiled only into selftest.cpp's executable (src/viper/CMakeLists.txt:10), so (b)'s
  argument is good; prove it by hashes of `cerastes` and `cerastes-fe` before and after. If the lint fixture changes too (question 4),
  "scripts/ is what the check ran on" is no longer true; (b) then rests on `static` running again, which it includes.
- Order I advise:
  1. Ask him now, with the 15-minute timer; without an answer, (a).
  2. Meanwhile let the 765 cases and local tests-7 end. Commit only when both are read, so that one commit takes every correction.
  3. If (a): do not let clang4 finish parts 2, 4 and 5 at the old commit. They would run twice, and the owner's standing answer is to
     stop runs on a build that a queued fix replaces (questions.md:28-30). `box.sh drop tests-4-of-7 tests-5-of-7`; end part 2 by the
     session's guarded tool. Start the new commit with 2, 4, 5: the same reds are found, and the results count.
- Alternative: finish 2, 4, 5 at 9c769c11c3 first. Right only if he answers (b).

4. The same fault elsewhere
- Soundness: no soundness content.
- Answer: settled. Your 765 are the right set. I compared the check lane's 6,405 cases with S/diag/main: 1,312 are new or changed; 547 of
  them are not in todo.txt, and each of those is in the share of part 1, 3 or 6, whose self-test stages ran (3 and 6 green, 1 with the
  one red). The 765 are the shares of 2, 4, 5 and 7, plus range_freed. After them every new or changed case has been judged once.
- order_after is the only case in selftest_cases116 to 126 that a search for `k.fail(...)` with a count of 2 or more on one line finds. I
  did not search the older files or calls that span lines; the 765 cover those.
- The C and C++ tests of parts 2, 4 and 5 have not run in this check; the new check covers them.
- Lint fixture scripts/testdata/atom_reads/siteread_order_after.vpr: no suite that uses it reads its `expect:` lines. Never edit them by
  hand: the header has one line per expected error (selftest.cpp, `header_lines`), so the corrected case moves up one line (L198 becomes
  L197) and the .map moves with it. Copy BOTH files from the new self-test's output, in the same commit, and run the classes that read it
  (test_lint_viper.py `StatedExemptionTests`, and test_lint_mutate.py's class at :4148) before the commit. Leaving it as it is
  breaks nothing (other fixtures already differ from today's output) but keeps a false header.

Findings the brief does not raise
- (should fix) The 765 run reads S/check/wt/build/vir-selftest, and local tests-7 runs in that same tree: its self-test stage begins with
  `rm -rf build/vir-selftest` (scripts/check.sh:259), and its log is already at the last test directory. "File missing" failures in
  todo.log would come from that, not from the tree. Copy the directory and run the lost ones again.
- (should fix) il-analyst-R1-report-1.md:40 says "6 siteread_* as expected". That is false for these; correct any status text that rests
  on it, and note for process.md: a new self-test case goes through run_tests.py before its commit.

Checked: the three cases' Viper and maps, their builders, `fail_only`, Silicon's rule for `assert false`, the C twins and their PASS lines,
the coverage of the 765, check.sh, the lane's README, questions.md:23-45, 498 and its followers, handoff section 4, plan.md. Nothing was run.
From the brief, unverified: the red's repeat (3 of 3), clang4's logs, and that S21's build writes the same file.
Needs: the results of S/diag/todo.log (empty at 12:23 UTC) and of tests-7's self-test stage. A new red of another shape comes back to me.
