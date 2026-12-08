# M4.5f4 session 3 (2026-12-08): details behind the status entry

**Audits** (saved by the orchestrator from the auditor's hand-back):
- `auditor-report-D-1.md` (Audit D, 30 minutes, snapshot `c56cfa01` over `84454f46`): no blocking; no wrong program
  verified in its probes; checks 1, 3 and 4 hold. SF1 (the Memory page's `--strict-owner` sentence was wrong: the mode
  refuses a node kept in a plain local and accepts one stored straight into an owning member) page fix and pins;
  SF2 (a marked owning member to a list holder declared later is accepted when nothing covers it) page fix; SF3 (a
  contract's or invariant's read of the first node of a written list is reported too, `postcondition` in an
  `ensures`) page fix, pins and record 0071's "Listed limits"; SF4 (a permission atom beside a covered list: no test)
  pins; SF5 (the M4.8 refusal of a non-list owning sibling missing from the page) page fix; N1, N2 page wording; N3
  noted (the pin is right); N4 pins (a comma pointer, a global node pointer, `restrict`).
- `auditor-report-D-2.md` (re-read of the fixes, 10 minutes, snapshot `5e9f6b37` over `c56cfa01`): no blocking. SF1
  (the comma and global pins were not correct programs) rewritten; SF2 (`own_list_reject_restrict.c`'s extra rows)
  settled under question 498's precedent (`internal/questions.md`); N1, N5 test comments; N2, N4 page wording; N3
  noted (the pass:[C++] type name stated once).
- `auditD-probes/`: the 47 probe programs of Audit D (the Viper and outputs under `/tmp` were deleted at the close).

**Agents** (reports, state files and briefings in `build/m4.5f4/s3/`, kept in the worktree):
- edg-backend (one instance): report 1 (the build current, the base binaries frozen, the base regeneration 9,290 files,
  the VIR self-test, `rejections.py`), report 2 (the call row's text in 53 tests' maps; `internal/encoding.md` +7
  lines), report 3 (Commit 4's proofs, below).
- test-mutator (two instances; the first retired at 113K tokens after its mutation lane): reports 1 to 3 (the consumer,
  its twins, the 14 doc examples, the mutation run), 4 to 6 (the audits' pins and fixes).

**First-run corrections of new tests** (question 160; each with its run output in the test-mutator's reports):
- report 2: five doc examples cut from untested shapes met refusals the record states (a written list instance
  beside a result site, record 0069 item 4 and 0071 item 5; `cerastes_live` beside a site, item 4) or had a `main`
  that broke a precondition: reshaped from exercised shapes before any `expect:` line was settled.
- report 4: `own_list_reject_restrict.c` 2 rejection rows to 6 (the same cause on four more clauses);
  `own_list_strict_owner_direct.c`'s twin line.
- report 5: the twin header's placement (a harness rule).
- report 6: the comma and global pins rewritten as correct programs (`(void)` casts drew EDG warning #550 in
  pass:[C++]; real uses instead).

**Proofs of Commit 4** (edg-backend report 3, on the frozen base binaries, `cmp`-identical to the build): the
regeneration 9,330 files, the 9,290 of the base byte-identical (`vprdiff`: 0 differences, 40 new = 20 files in 2
modes); the VIR self-test 4,265 + 963, 0 problems, `diff -rq` empty; `rejections.py --base` 5,182 lines, identical;
`lint_viper.py` over the regeneration 9,330 clean and over the self-test (as a file list, `check.sh`'s form) 4,265
clean; `format.sh --check` 112 conform. The test-mutator: `run_tests.py --check-headers` 8,165 ok; the consumer and
its twins 70/10 on the first run as pre-registered; `viper_mutate.py --new-vs` over the 11 new must-fail files 124
mutants, 46 groups, 40 unkilled, 0 new (each unkilled shape is in the base). The orchestrator: `build_docs.sh` and
`check_doc_examples.py --html build/doc` 28 pages, 490 blocks, 0 problems. **Not run:** `rejections.py` after the
three rejection pins of the audits (`run_tests.py` checked their rows); the regeneration's lint after the audits' pins
(their kept Viper linted separately, all but the two pins rewritten last; the full check's lint, 9,342 files, covers
them all); the VIR self-test preflight (no new case). `check.sh` does not run `rejections.py`: it was not re-run, and
it cannot have moved, since the session changed nothing in `src/`; `run_tests.py` checked the three pins' rows.

**The full check** (`~/cerastes-e1e2/base/build/m4.5f4-s3-check.log` on the box): 22,110 passed, 0 failed, 12
skipped; native-ok runs clang 4,050, GCC 4,050; the Viper lint 9,342 files; the VIR self-test 4,265 + 963; the
token table OK; the walker oracle 136 goldens, 1,924 facts, 0 failed; the docs 28 pages, 490 blocks, 0 problems.
