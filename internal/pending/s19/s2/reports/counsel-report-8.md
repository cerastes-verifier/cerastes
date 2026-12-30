# counsel, call 8 (S19 session 2): checkpoint before the close of the session and of the row S19

**Proceed after the changes.** The code can stand as committed; I found nothing that reopens Commits 2 and 3. Before the lint's commit: finding 1. Before the documents' commit: findings 2 to 4, all text. The rest is should-fix or note.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2.

## Findings
1. **Blocking until done: the lint's closing runs** (lint-owner-7, live at 20:45Z).
   - `_rows_run_before` in the worktree already equals the auditor's `trial-fix.diff`, line for line. So no fourth audit round for it.
   - The auditor ran that fix on 94 + 445 texts only, not on the suites or the corpus. Both must end green: the 16 known MANIFEST lines and nothing else.
   - If should-fix 1 (`change()`, the one-line `if`) goes in, it is code that no auditor tried. Read that diff yourself: it may only refuse more.
2. **Blocking (text): two statements say more than the evidence about what is not fail-closed.**
   - Record 0086 "As built", last lines: "The audits found no wrong program that verifies on the committed code and not on the base." Audit Q3, note 2, found two: `c > 0 || cerastes_forall(nonneg, p + 1, 0)` in a loop invariant with a dead `p`, and `cerastes_forall(nonneg, q + 1, 0) || c > 0` in an `ensures` after `free(q)`. Both verified on b4; the base refuses both for their position and verifies the same claim in an older one.
   - Replace with: "The audits found no wrong program that verifies on the committed code while the base accepts none of its kind. Two forms verify in the new positions that the base refuses there for the position only: a quantifier over no elements from `p + 1` with a dead `p`, and `cerastes_strlen(s)` of a freed `s` as an argument in a `check`. The base verifies the same claims in its older positions; both belong to 2235 (b)." (The second form under `||` in a `check` is by reading; only its plain form was run.)
   - `owner-review.md` ("all fail closed as built") and handoff §2 step 7 ("all fail closed") cover 2239, whose own text in `questions.md` calls these two "not fail-closed". Add: "but for two older forms under 2239, not fail-closed, which wait on 2235 (b)".
3. **Blocking (text): 2235 (b) is the owner's, open and not fail-closed, and is not in the handoff's §8.** It is one sentence in §3, without options or consequences; the three questions that are in §8 all matter less. Put it first in §8, for example:
   "**2235 (b), from S19. Should every annotation ask that a pointer it compares still points to a live object?** Not fail-closed, and older than S19: a loop invariant `p != NULL`, or a `check` through a `pure` function that only compares, verifies with a `p` whose object has ended; in C that value is indeterminate, and a contract that runs executes the comparison. Nothing false follows in the model (record 0037 item 12). (a) Leave it, said on the page. (b) A row of its own (S10's input): programs that verify today may be refused. **Until you answer:** S19's new positions refuse such comparisons."
   Then cut the sentence in §3. I do not recommend an option: the choice is his.
4. **Blocking (text): 2242's first line is too mild.** "No soundness content if built as described", but change (2) is "a new shape of a trusted contract" (`il-analyst-C7-report-1.md`; `m8.md` says so). A mistake there could let a wrong program verify. Write: "Today it fails closed (no answer). The repair rewrites a contract that the tool trusts without proof, so it needs a record and an audit." Say also that the three times are hand-edited Viper, one run each, not the tool. The same in `questions.md` 2242.
5. **Should fix: 2241 recommends a value nobody ran.** Only `-Xss160m` was measured. Add "256m was not tried". The rest is right: six places, and no verdict can come from an overflow.
6. **Should fix: Part C's mutation run is missing and is no listed deviation.** Plan §7 asks for it over each part's new must-fail tests. The status entry says "Not run over Part C's tests" outside "Deviations". List it there, and give it a home: plan §6, the last session, step 4 ("the rows' new tests"). `s19.md` "For the join" must name it: 23 must-fail tests, with `test-mutator-9-report-1.md` as the starting list.
7. **Should fix: E12 is named nowhere for the join.** The old `s19.md` said that M4.8's `692dcdc525` settles it; the new one dropped the line, and the status entry is silent. I checked: that commit is on `m4.8` and has `pass_through_untied_wrong.c` and its twin. Restore one line in `s19.md` and one in the status entry.
8. **Should fix: `run_contracts.py`** (plan §7, each commit).
   - `s19.md` says only `forall_pointer_loads_positions.c` has a `main`. That is true of Parts B and C; Part A has two more, `call_ten_pushes.c` and `const_stat_struct_lend_live_keeper.c` (session 1: the second does not link).
   - I found no log or state line for the runs that `s19.md` reports. Name the evidence, or say "by hand, not kept". Say whether `call_ten_pushes.c` was run.
9. **Should fix: `s19.md` line 3** still has two lint commits (`@2L@`, `@3L@`); there is one. Its "Gone: builds, worktrees, lanes" is not true yet: `base-wt`, `a2-wt`, `b5-wt`, `d1-wt` and nine `refs/tmp/s19-s2-*` stand.
10. **Should fix: status entry, table T-C.**
    - It was measured on Commit 1's build, not on the closed row. Say so.
    - "C12's right program is up to four times faster" holds for one of two (`call_struct2_cell_R`); `call_struct3_keep_R` is unchanged.
    - "The rest is unchanged": C14's `j06t` takes half the time.
    - A lost verdict is worth its name: `call_struct3_keep_Wa` in C++20 gave its error in 36 s and gives none in 300 s now. No test in the tree has that name.
11. **Should fix: record 0086's header** lacks 2240 under "For his review" and 2241, 2242 under "Open". `s10.md` says that each record names what its audits did not reach; 0086 does not. One sentence: C++20 mostly by sample, `--exhaleMode=2` not run, Part C without mutants.
12. **Note: placeholders.** `@COUNSELN@` = 5 (calls 4 to 8). `@WRONGN@`: 11 (QL) + 33 (QL2) + 8 (QL3) = 52 reported, 2 more rejected. `@LAST@` is the lint's commit if it is the last one that touches code.
13. **Note: the handoff's size.** 40,952 bytes against 40 KB (40,960), 195 lines. Findings 2 to 5 and the placeholders need room. The question numbers in §2 step 10 can move to a note.
14. **Note: before scratch goes.** `programs.tar.xz` is of 14:38 and does not hold Audit QL3's texts (`S/audit-ql3/p`, `q`), which the kept report names. Add them, with `trial-fix.diff`. Copy lint-owner-7's report and this one to `reports/`, and the missing briefings (lint-owner-6, 6b, 7, auditor-QL2, QL3, counsel-8). Delete `w3` only after the corpus run.
15. **Note: staging.** `AGENTS.md` and `.codex/` are not yours: commit by path. `scripts/testdata/{bound_args,quant_audit,quant_positions}` are untracked and belong to the lint's commit. No Claude trailer (CLAUDE.md).

## The brief's questions
1. **Acceptance (plan §8).** Met: the record with its read before code; a pair for each rule by the test lists; the six flips and no other `expect:` line but 2236's two (the owner's); both proofs; the audits of Parts A to C; the pages; the check recorded as owed. End to end: `call_ten_pushes.c` is in the tree, `m4e.c` verified in session 1, and `call_lend_struct_eight.c` prints 99,281 bytes, just under the 100 KB.
   **Not met, and to be said so in one line of the status entry:** C3 (half closed, 2241); E20's form at a `return` (2233); Part C's mutation run (6); E12, met on `m4.8`, not here (7); the lint's commit behind *each* tool commit (deviation 4); the lint's suites, run class by class and not through `run_selftests.py`.
2. **Truth:** findings 2, 4, 8, 9, 10. What I compared and found right: 20,085 programs and five differing; ten files, one line each; 7,565 refusal runs, 0 changed; 6,296 + 2,049 self-tests; 19,889 / 15,094 / 4,793 / 2 of `unname.py`; 1,473 mutants; 55 of 66 and 11; 41 tests of Part C; 90 files of Part B (89 tests and a page example).
3. **The three questions:** 2233 is good as it stands. 2241: finding 5. 2242: finding 4. A fourth is missing: finding 3.
4. **The handoff:** enough for the join with findings 6 and 7. Nothing was lost by the shortening: M4.5e1f's commits stand in `done.md` and `status.md`; 1921 to 1925 and 1560 in full in `owner-review.md`; S10's deferral in `plan.md` row 3. The title still says that S19 can start; two words mend it.
5. **What stops the close:** findings 1 to 4, nothing else.

## Checked
- Read: plan §2, §3, §6 (last session), §7, §8; the state log; the status draft; the whole diff of the documents; record 0086 from item 8 (c) on; questions 2220 to 2242; the audit reports Q2 (most), Q3, C2, QL, QL2, QL3; the reports of test-mutators 8 and 9, edg-backend 7 and 8, lint-owners 5 and 6, il-analyst C7; table T-C.
- In git: `src/` at HEAD differs from the proved d1 by two comments; the `expect:` lines removed since the base; no Claude trailer on the row's commits; no `inhale` in the lines that session 2 adds to `src/`. Every full `internal/pending/s19/` path that the documents name exists.
- Unverified, from reports: every Silicon verdict, the test runs, the lint numbers, the cleanup of clang4. `build/doc` is newer than both pages, but I saw no log that the last docs build and `check_doc_examples.py` were clean.

## Needs
- lint-owner-7's report: the two suites and the corpus on the final code.
- After the lint's commit, one `git merge-tree` against `s20`, `s21`, `m4.8` and `s15`: all four have moved since the conflict list was made, and `lint_viper.py` has changed.
- The clean result of `build_docs.sh` and `check_doc_examples.py` for the pages of Commit 3 (state log or a log file).
