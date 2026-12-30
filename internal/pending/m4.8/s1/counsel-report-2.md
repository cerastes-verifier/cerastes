# counsel, call 2 (M4.8 session 1): checkpoint before Commit 2 (Part N)

**Proceed after the changes.** No blocking finding in the code; one gate is still open (B1), three texts to mend (F1 to F3; S1 and S2 are the audit's numbers).
Questions: 4 answered, 0 sent back.

## Questions
1. **S1 and S2 mended?** *No soundness content (tests and one test tool).* **Settled: yes, both as the audit asks, and no further audit is due.**
   - S1: `rejections.py` `evaluate_verify_run` sets `res.failure` on a note before the 0/1 split, so nothing is recorded; its self-test fails with
     the branch disabled (H's report 3; I did not see that run's output). The change can only turn a mismatch into a failure.
   - S2: `selftest.cpp` lines 43 to 48 of the test program and the two `refused` cases are the audit's text. `eb3-mut/report_id.cpp` and
     `report_function.cpp` differ from today's `report.cpp` by the one weakening each; each log shows exactly the new case failing, 1 of 2321.
   - `report.cpp`, `report.h`, `pipeline.cpp`, `run_tests.py` and `mutate.py` are byte-equal to the snapshot Audit N read (593fd8621a), so its verdict still covers them.
   - Alternative (a second audit): nothing new for it to read.
2. **Beyond record item 2, or short of it?** *Fails closed.* **Settled: the code does 2a to 2f and nothing more**, but for the text in F1 and F2.
   Read for it: head name and `__wf`; test before the merge; "every failure"; pair refused; hook withholds the text; order and once; status 0
   impossible (`pipeline.cpp`: errors non-empty whenever a note exists); every failing case of 2c; the nine files, each with a verified twin.
3. **Pages:** true but for one sentence (F3); plain enough after it.
4. **Part N before Part P:** *no soundness content.* **Settled: yes, commit it first.** The plan gives the parts no order (Commits 3 and A are already in),
   the split point is "after Commits 1L, 2 and 3", and the parts share no function. Evidence without Part P exists: driver-only `n1` gives 2e's
   statuses; the nine negatives pass on `n1` (Audit N, 18 of 18); their nine partners end with status 0 on the base in both modes (`tmh2-out/*.exit`).
   The alternative (wait for P) ties N to P's open slow test for nothing.

## Findings
- **B1 (blocking until run; no code change): the commit's own tree has not been checked.** The header, page and script runs so far were on the mixed tree. On a tree that holds only
  the commit (the index): `run_tests.py --check-headers`; `format.sh --check`; `build_docs.sh`, then `check_doc_examples.py --html build/doc` (plan section 7,
  "each commit"); `test_mutate.py`, `test_viper_mutate.py`; of `test_run_tests.py` the `InternalNote*`, `Rejections*`, `RealDriverTests` and
  `TwoReadingsFailurePathTests` classes. `RealDriverTests` must run after the raise to 2321, on a driver that prints 2321 (`n1` and `p1` print 2319 and would fail).
- **F1 (should fix): record 2b's new sentence names two hooks; there are four.** `verify_main.cpp:1161-1178` also withholds `system_fixture` and
  `include_evidence` from the pipeline; `encoding.md` section 5 says so. Write: "(The hooks `library_fixture`, `vlibc_source_fixture`, `system_fixture` and
  `include_evidence` are not handed to the pipeline, today as before: the rule stays on under them.)" It states a fact and changes no rule.
- **F2 (should fix): record 0011 has no pointer to 0088.** Items 8, 9 and 11 are amended, and 0011 lists its amendments by date (l. 678 ff.). One line, for example:
  "*2026-12-30, amended by 0088 item 2 (M4.8): items 8, 9 and 11: an internal row that fails in a C function with a user error of its own is a note, status 1.*"
- **F3 (should fix): `verifying.adoc`, "Mend the errors and run again: the note goes with them."** Not always: an independent defect comes back as status 3
  (record 2d), and the page does not tell the user so. Write: "Mend the errors and run again: the note usually goes with them. If the internal check still
  fails when its function has no error of yours, the run ends with status 3, as every other failure of the tool does: that is a bug in cerastes. An internal check
  that fails never ends in `verified`." In `error-messages.adoc`: "it usually goes when the errors of that function are mended". In the same section's
  first line, "of its own encoding" reads easier as "of its own translation".
- N1 (note): stage by path and by hunk. `error-messages.adoc` hunk 1 only (hunk 2 links to Part P's `#order-of-members`). Leave out `.codex/` and `AGENTS.md`:
  untracked, written 21:43 local time, in no entry of the state log; find out whose they are, do not delete them.
- N2 (note): `test_run_tests.py` also carries lane A's `TwoReadingsFailurePathTests` (question 1020). It is not Part N: say so in the message, or commit it apart.
- N3 (note): `tests/README.md` names `mutate.py` and `viper_mutate.py` as readers of the note; add `rejections.py` (a failure, never a record).
- N4 (note): `doc/.../dev/testing.adoc` "Outcome kinds" has no `internal-note` row. It points to `tests/README.md` for the whole grammar, so this may wait.
- N5 (note): `viper_mutate.py` over the nine new must-fail tests is owed after the audit, in the background (plan section 7); log it.
- N6 (note): the commit message carries no Claude trailer and no session link (CLAUDE.md, Conventions), whatever a tool's default says.

**Expectations:** no golden changes. Against the base, the only `expect:` lines removed from existing files are 2201's two flips; both are Part P's
(`ptr_arith_order_two_objects.c`, `ptr_spec_order_members_wrong.c`) and must stay out of this commit. No `inhale`, `assume` or Viper change in Part N.

## Checked
In the sources: the whole Part N diff, record 0088, plan sections 6 and 7, Audit N, the advisor's report, the mutants' files and logs, `tmh-p1.log` (all
18 Part N files pass on `p1`), the live self-test log (2321 passed), `DRIVER_SELFTEST_MIN` (2321 now, with its comment). I ran only the pinned
clang-format in dry-run mode over the four driver files: clean.
From the reports, unverified: the audit's whole-tree comparison and its lane runs; H's `Rejections*` 47 of 47 and `VerifyHeaderTests` 14 of 14.

## Needs
The outputs of B1's runs. If they are green and F1 to F3 are in, commit without another call.
