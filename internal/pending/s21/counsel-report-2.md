# Counsel report 2, S21 session 1: checkpoint before Commits 1L, 1b and 1bL, and the parking of F3

**Checkpoint: proceed after the changes.** 1L: proceed now. 1b: after its proof is read and items 1 to 4 below. 1bL: after its suites, its corpus lint and item 5. F3: park, but its README is not enough yet. Q1 to Q4 answered; nothing sent back to the owner.
W, S as in the brief; R = S/b1src (staged). I ran no build, test or verifier.

**Runs at 18:17 UTC.** Corpus lint of 1L: done, 26170 files, 0 with findings. Whole-tree proof of b1: NOT done (`steps.txt` has only `st rc=0`; about half the `.vpr` written; no refusals yet). 1bL's two suites and its lint of b1's corpus: no result on disk.

## Q1. Yes, in the order 1L, 1b, 1bL
**Soundness:** fails closed. 1b's src diff adds asserts of what the unchanged invariant asks, and smaller snapshot amounts; no added line has an `inhale`, `assume` or axiom. Audit 4 found nothing blocking; what changed in lower.cpp after it (a2da21bf90 to b1) is only the joined row's message.
**Expectations:** 1b changes none that the owner did not allow. Removed or replaced assertions: the four `mb_beside_heap_*` cases (2304 item 1) and the row count 6 to 9, twice (item 4). No `expect:` line of an existing test. The dropped `? (write` prohibition contradicts the text he allowed; three snapshots pinned to the end of the line replace it, which is stricter for the place under test. Say so in the commit message. 1L's fixture is his item 3; 1bL's are items 2 and 2309.
**The lints:** 1L's scripts are byte for byte the audited L1.

Owed first:
1. **Blocking, 1b:** the proof finished and read: `unlive.py` on S/b1/vpr and S/b1/st against S/base, and the refusals. `cmpreg` against c2-regen alone is not the plan's proof (§2: given back to the BASE's text).
2. **Blocking, 1b:** `internal/pending/s21/tools/unlive.py` as committed (6ae35522f3) does not know the joined rows ("joined": 0 hits; S/tools/unlive.py: 11). 1b does not stage the new one. Without it the join cannot give 1b's programs back. Stage S/tools/unlive.py, and auditor-report-4.md, which is not in `internal/pending/s21/` either.
3. **Should fix, before 1b (§7, each commit):** no record of `build_docs.sh` and `check_doc_examples.py` on R's page, nor of `run_contracts.py` levels 1 and 2 over the three new verified programs. Format, headers (16627) and the harness (186 passed) are recorded.
4. **Should fix, 1b:** the texts of Q2.
5. **Should fix, before 1bL:** it edits `loop_place_conjunct_problem` (22990 of the plan's base) and `loop_place_row_problem` (23076). 22990 is in S20's column (§2), and the state log's announcements (02:58, 16:10) do not name these two. Tell s20 and m4.8; list it.
6. Note: the mutation lane over the new must-fail tests (§7) has no run in the log, for Commit 1 or 1b. Not due before a commit; run it, or record it as owed, at the close.
7. Note: commit by explicit paths. W's tree still holds F3's code and 2L's lint, and an untracked `--help/` (182 MB of emitted Viper, 10:41, a mistaken output path) to delete at the close. AGENTS.md and `.codex/` are the owner's.

## Q2. Four sentences to change, two to add
1. **Untrue.** R/doc/modules/ROOT/pages/memory.adoc:1107 "One shape can still end without a verdict". A `return` after a kept `live` share, with two equal literals held, is exit 3 too (e55; your own m8.md says so), and the page lists loops over loaded or global pointers at 2272-2278. Proposed: "Some programs can still end without a verdict (exit status 3): in a program that also allocates memory, a loop that writes through ... as well); a function that holds two literals that may be one object, at its `return` after such a call; and the limits listed with lending."
2. **Too narrow.** memory.adoc:1104 "can be reported twice": w8 gives three lines (G5 report). Write "more than once".
3. **Untrue.** internal/encoding.md:3632 "a function with one group has one row a field": a `const` structure with two leaves of one type has more (lower.cpp's own comment on `block` says so). Write "a function that holds only one group gets no joined row" (by reading: a literal has one row a field, and rows of `const` objects only are never joined).
4. **Unsaid.** encoding.md, "Two errors at one loop": add the third line of a heap program (the place's own "ends without the permission" row, w8). In "What the lint asks" (3662-3664) add the joined rows; only the record names them.
5. **Unsaid.** Record 0087 item 5 names no remaining exit 3 but 0075's two. Add h57's shape (a local that is a parameter or points into a `const` array, written through) and e55. T-G's row "a write through the pointer into the literal, or into the `const` array: `permission`" does not hold for h57 (Audit I, note 3).
6. Note: record item 5 "two old self-test cases": four, with the `_vacuity` variants. The "Once" line there is not wrapped.
The two `permission` lines are said in all three texts. m8.md: no untrue sentence found; "a `return`" there is right.

## Q3. Parking is right; the README is not enough for a cold start
**Soundness:** fails closed; no audit found a wrong program that verifies.
**Why right:** plan §2 stops on "a program that verified and is now refused". The owner's 2308 allows only dead-code uses, once an audit confirms it; auditor-report-8's ten programs run every line. The pins stay as they are, so no flip is taken.
README (S/close/pending/f3/README.md), to correct:
1. **Blocking for the close:** `f3-src-tests.patch` and `f3-docs.patch` do not exist in the folder. The only copy is S/f3-parked/f3-on-f4.patch, under S, which the close deletes with the refs.
2. **Wrong base.** That patch is cut on F4's first form. `git apply --check` fails on 1b (record, encoding.md, m8.md, no selftest_cases123.inc) and on f4b (selftest_cases123.inc). Cut it again on the session's LAST commit, check that it applies there, and name that commit. Keep a full patch against 1a51161637 as well.
3. **Untrue:** "the record already holds the rule text". The committed items 1 and 2 are the advisor's version; *used*, *stored first*, *held* (`hdb_`), *stays null* (`nul_`) and the limit exist only in p6's record. Put them in the docs patch, with the five false texts that auditor-report-8 lists (answer 4) marked as such. questions.md, 2308, points to "record 0087 item 2, B9", which is not there: point to the report.
4. **2308 is answered.** Replace "without the owner's yes" by his yes and its condition, word for word. In ../README.md the rows `held/` and `lint/` 1L go once those commits land.
5. **2L is not wholly audited:** lint-owner-6's `lint_bound_exemptions` came after Audit OL, with one loosening it names itself (`assert G ==> (lob && ((A == B) && true))`). Say so; an audit is owed.
6. Add: the harness command and list (98 files; the README says 86 tests), times (B1's program 60 to 145 s), how to rebuild the frozen base, and a limit: one repair and one audit, then the two pins stay and F3 goes to M8. That is the README's own "way out", made a rule.
7. Add: record 0087 must say at items 1, 2 and 4 "not built; parked", or a reader of the branch takes them as built.

## Q4. Deviations to name (from 05:21)
1. Part 3 was started after a compaction, against the owner's rule, and stopped at 05:49; the session went on through a second compaction (11:21).
2. The plan's commits were cut otherwise: E4 left Commit 1 for 1b; 1L landed after it; Commit 2 did not land; F3 parked, F4 alone (state its outcome), F5 paused and unaudited. S21 is not closed, and its flips are not taken (F4's only if it lands).
3. The joined rows are a rule that neither the plan nor the advisor's read had; read by Opus only (audit 4).
4. F3 went to a fourth round by the log's count (15:30), beyond the three allowed, and had four audits; more whole-tree proofs than §7's two (p4, p5, none committed). The p6 harness run was stopped: no result.
5. 2308 was first put to the owner with too narrow a class, and 2304 with "no committed expectation" for the cure; both corrected to him. 2309 was missing from 2304's list.
6. 2305 to 2307 settled narrower than the record's text; 2307 with a limit (a pointee with owning members).
7. Lint edits outside the column: `lint_held_snapshots`, `carrier_row_problem`, `range_atom_row_problem`, the two call sites in `lint_quantified_rows`, and the two of Q1 item 5.
8. `run_contracts.py` level 2: 6 of 8 of Commit 1's programs do not build. The mutation lane is not run. `emit.cpp`'s unmapped `if.failed` (B8) is not built.
9. Harness runs were local, not on the lane (14:02). `unlive.py` has no Part 2 shape. Agents ran past 250k tokens (O5 279k, lint-owner-4 253k).
10. Fable: two calls, both named in the plan (the advisor's read; Audit O). All re-reads were Opus.
From before 05:21, for the same list: the full bootstrap in place of `--build-only`; 2301's rule in place of the plan's text; E9 to M8 (2302); 2303.

## Checked
In the sources: the staged diff of R and its two differences from b1; b1 against the audited a2da21bf90; 1L against L1; 1L to 1bL (lint_viper.py, fixtures, removed assertions); audits 1, 4, 7, 8 and the head of 9; G5, E4 and lint-owner-7 reports; plan §2, §5, §7, §8; the state log; questions 2300 to 2309; both READMEs; `git apply --check` of the F3 patch.
From the brief or the log, unverified: the owner's typed answers; the harness, Silicon and self-test counts; that 1bL is L3 as a set (lint-owner-7's comparison). F4's repair not read.

## Needs
S/b1/steps.txt ending in ALL, with the unlive.py result; 1bL's suites and corpus lint; the docs and run_contracts output for 1b.
