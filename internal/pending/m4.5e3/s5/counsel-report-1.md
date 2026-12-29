# counsel, call 1 (M4.5e3 session 5, before Commit 7): PROCEED AFTER THE CHANGES (4 questions answered, none sent back)

No finding is a wrong program that verifies. W = the worktree, S = W/build/m4.5e3/s5. State read 23:04Z to 23:07Z.

## 1. Commit 7 against section 4 "Proofs before each cut" and section 8. Soundness: no wrong verdict found; findings fail closed
1. BLOCKING. The lint of the regenerated corpus has no result. S/asm/steps.txt: "vlint rc=143 seconds=23"; S/asm-logs/vlint.log is empty. S/edg-backend-3/proofJ-rest.sh says the proof was killed in "headers" and starts there,
   so it never repeats vlint, and cmpJ.py will not show it. Both lint commands (S/asm/vpr and the self-test files of the 6165/2005 build) are owed on the FINAL lint, 0 refused. The finished stlint used the old lint. Use --jobs: stlint took 675 s with one job.
2. BLOCKING. Still to pass, as you list them: the refusal comparison (cmpJ.py), Audit P, the lint's re-read, both lint suites, all on the final files.
3. SHOULD FIX. The lint refuses a legal A1 loop: forall(nonneg, a, x.top) over a local structure (S/mutator-tests3-state.md, 23:01Z; probe/lintloop.c, lintloop_noaddr.c; S/mutator-tests3/movedlint.out). The state log does not show that lint-owner3 has it. The tool verifies the form
   and no test holds it, so check.sh stays green and hides it. Admit it by its exact form with a positive test, or list it in item 11's "refusal of legal text" and in m4.8.md.
4. SHOULD FIX. Two passages of memory.adoc are false since Commits 5 and 6: 641-644 (an array member cannot be passed to a quantifier or a `pure` function) and 1884-1887 (the same for a global array in a contract). They are among the plan's not-yet passages (Part D, so Commit 8 at the latest).
5. SHOULD FIX. memory.adoc, "A count read from memory", the not-accepted list names the contract of a pure function only. Item 8 also refuses CERASTES_KEEPS and a function-pointer type's contract. One bullet.
6. SHOULD FIX. Three tests are untracked and absent from `git diff`: forall_argument_reads_index.c, negative/..._index_wrong.c, negative/..._moved_wrong.c. Add them; leave out .codex/ and AGENTS.md. (S/mutator-tests3/commit-files.txt has the list.)
7. SHOULD FIX. @PROOF@, @LINT@, @TESTS@ are open in S/orch/asbuilt-c7.md; the carriers of item 11 (its sentence "a limit without a carrier blocks the commit") must include Audit CL's S1 second edit, S2 and N1 if they stay limits.
8. NOTE. Deviations to list: 21 files forall_argument_reads_* against the cap of 14; code begun before J was green; Audit CL; one agent for both files' strings.
9. NOTE. check.cpp's text for `old` in an argument still says "reads memory or holds `old`": a backstop, reword in Commit 8. forall_argument_reads_check_wrong.c:140 has a blank line at its end.
10. NOTE. In W, edg_tree.py and vlibc_tree.py fail (S/edg-backend-3/static-stages.log): the pins' remotes are not fetched here. The checkout that runs the joint check needs them.
11. NOTE. negative/forall_argument_reads_reject_use.c L76 (a new row, not committed yet): the expected tag was corrected after the first run from unsupported_annotation to unsupported_expression, an older rule's (S/mutator-tests3/idx.log, idx2.log). Allowed by question 160; list it.
12. SHOULD FIX (before the cut). forall_argument_reads_check.c was edited at 23:01:25Z, after its last logged run (S/mutator-tests3/moved.log, 22:59:58Z). Run it once in both modes, and regenerate and lint the Viper of every test added or edited
   after the regeneration (22:51Z): _check, _index, _index_wrong, _moved_wrong, _reject_use.
The src diff: I read it whole. Gates, backstops and lowering agree with item 8, and the encoder's and checker's walks agree with each other. `encode.cpp`, `check.cpp`, `lower.cpp`, `vir.cpp`, `vir.h`: our changed lines are the same as in Audit C's snapshot c1. No inhale or assume is added.
F-4 is as approved; no other existing test file is changed. Floors 6165 / 2005 match il-analyst-v3's build.

## 2. A further hole of the lint. Soundness: no soundness content for the tool's verdicts; the net only
Settled: (a) with a carrier, (b) without, which is record 0082 item 11's own rule. (a) holds only if: the fault was planted in emitted text and the named test was RUN and turned red; the limit and carrier are written in item 11 and "As built" in the same commit; the older lint did not catch it (a regression is
repaired, never listed); no corpus file is refused. Any edit of the lint after the suites began makes them stale: run them again, or (b).
Alternative: always (b); it costs only tonight's joint check, and is right if a carrier has to be written in a hurry.

## 3. Commit 8's texts. Soundness: no soundness content
Settled: no further audit; I read all 32 pairs. In memory, against W: every count matches, and no "Part F", "M4.5e1e2" or "M4.5e3" is left in a string outside the self-test. Conditions: build, format, self-test (one changed expectation, cases37:916); refusals compared in exit, tag and line.
t-f-commit8.md misses two of S15's files, found by `rows S/base/rej-out`: const_mem_reject_array_global.c and const_mem_reject_array_local.c (both modes). Add them, or the comparison stops on them. Not tonight if that comparison is not finished.
Alternative: an audit's read; it would add nothing that the comparison does not show.

## 4. Closing the row. Soundness: no soundness content
Settled: yes, after Commit 8, with the full check named as owed until the joint one is green. Not done yet: findings 4 and 5; "Part F" out of the texts; the row out of plan.md's table (line 234 still says sessions 1 to 4) into internal/notes/done.md (no row there);
"As built"; Audit P's findings; section 8's "Verification, end to end" commands; the status entry; the handoff (section 1 and the "What M4.5e3's sessions 2 to 4 leave" passage); the cleanup per machine (the old computer is not to be used: say so). Done: 1987 is logged; m8.md has session 5's block;
push and pop verify (forall_argument_reads_stack.c, the tutorial's arrays_stack.c); item 8's refusals are pinned in three reject files, the predicate by a self-test case only.

## Checked
Read: the src diff, record items 1, 8, 11, plan sections 2, 4, 7, 8, the state log, Audits C and CL, il-analyst-v3, mutator-ts and mutator-tests3 reports, steps.txt, proofJ-rest.sh, the doc diff. Taken from the brief or the reports, not re-run: the 0 differing .vpr files, all test runs, the docs build (made before the last page edits, if any).
## Needs
vlint's result on the final lint; S/asm/verdict.txt; S/auditor-report-3.md; lint-owner3's report and the re-read.
