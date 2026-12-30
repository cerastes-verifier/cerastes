# counsel, call 3: checkpoint before Commit 1 (Part P), M4.8 session 1

**Proceed after the changes** (B1, B2, S1 before the commit; S2 to S4 are text). No wrong program that verifies was found in the diff. Five questions: five answered, none sent back.

## Findings
**B1 (blocking until done). `run_contracts.py` is not in the gate.** Plan §7 asks for it at levels 1 and 2 over the new verified programs with a `main`, at each commit.
`S/chk1.sh` has no such step and I found no trace of a run in S. Twelve staged programs have a `main`: the ten verified `tests/memory/ch2o_*.c`, `ptr_spec_order_members.c`,
`ptr_order_member_trusted.c` (it calls a function without a body, so expect it to be skipped or not linked: record which). If Commits A and 2 did not run it either, it is owed for them too.

**B2 (blocking until green). The gate is still running.** At my last read `S/chk1/steps.txt` had `headers`, `format`, `docs` and `docex`, all rc=0. It must end with every step rc=0; `tests` covers every staged test and doc example (I compared `partp.txt` with the index).

**S1 (should fix, before the commit). "Older" is shown for one call form only.**
- Shown: `v6_array7.c` (seven `one_array(&a[0], &a[1])`) has no verdict in 600 s on the base and on p1.
- Not shown: `w1_nb6.c` (six `not_below(&s.y, &s.x)`) and `w3_either6.c` (six `either(&s.x, &s.y, 1)`) have no verdict in 600 s on p1. On the base `w3` was interrupted after about 190 s
  (`out-base/w3_either6.err`) and `w1` was never run. Both use exactly the forms whose meaning Part P changes. The control `w6` was interrupted on p1.
- The state log's "old forms cost the same" rests on `v2` alone (three calls, 18 s on both).
- Run `w1` and `w3` on `frozen/base`, limit 600 s, on the lane. No verdict: older, note it for the join. A verdict: Part P costs a verdict that the base gave; it fails closed, but plan §2 lists
  "a program that verified and is now refused or has another verdict" as a stop, so come back before committing.

**S2 (should fix, text). Question 2344 says "nothing assumes it"; that is too strong.** The same C order stands in a contract under a negation (`ensures(!(b < a))`), which a caller assumes. The
statement is still true there, so the answer holds. Write: "the statement is true of the addresses that the two members had, also where a caller assumes it (an `ensures` under a negation)".
The record's bullet says only "a `check`"; add "or another position of C's order".

**S3 (should fix, text). The comment in `ptr_order_member_contract.c` above `callers_members`** gives the cause as "calls in it that pass members". The base's evidence is calls that pass array
elements. Say "with the number of such calls in it". No `expect:` line moves. Rerun `--check-headers` and that test if it changes after the gate read it.

**S4 (should fix, a log entry). `check(!(p < ga))` verified on the base and is reported now** (Audit P, S1). It fails closed and follows from item 1a, but 2201 (a) told the owner that "every program that
verifies today still does". It is in the record (1e), `m8.md` and the page, and has no entry in `questions.md`. Add one beside 2344 for his review. No test pins it; a must-fail test can come with 1L.

**Notes**
- N1. The refusals are settled. `edg-backend-report-4.md` arrived while I read: tags and lines equal in 7,516 of 7,516. `cmprefusals.py` still prints 71 differing texts; with p1's own paths normalized I get 0.
- N2. The `expect:` changes in existing tests are 2201's two flips and nothing else. No golden file is in the diff.
- N3. Commit 1 is no split point: `lint_viper.py` does not know `rank` before 1L (plan §6 names the split after 1L).
- N4. Owed after this commit: 1L with its re-read, `viper_mutate.py` over Part P's must-fail tests, N5 of my call 2.
- N5. For the handoff: the `proof.sh` trap (over another checkout it compares the base with the base) also concerns S19 to S21 if they copied that tool; the run of `v6_array7.c` for the join (the program is staged; the reason to run it is not). Both notes stand only in `build/` now.
- N6. The four extra source files (`lowered.h`, `lowered.cpp`, `emit.cpp`, `prelude.h`) are a deviation from the plan's column: list it at the close.
- N7. The commit message carries no Claude trailer (CLAUDE.md), whatever a harness reminder says.

## Questions
**1. B1 of Audit P: not holding Commit 1 for the re-read.** *No soundness content for the tool's output; it is about evidence.* **Settled: right.** `one_complete_object` has two callers and each
stands with `c_order` (`lower.cpp`, `ptr_order` and `ptr_order_statement`); `src/vir` and `src/viper` are unchanged between p1's snapshot and the candidate; the auditor's `paircheck.py` and
the repaired `unorder.py` find the same 86 statements and 28 code rows. The lint half stays open until 1L, so 1L with its re-read comes before the session's close. *Alternative:* hold the commit; it
would add no evidence about this code.

**2. Question 2344.** *Not unsound: no wrong program verifies by it, and no false fact comes out.* **Settled: (a), keep, stated, for the owner's review;** the record's sentence is true, with S2's correction.
The order comes from `parent_of` and `index_of` of the two blocks, which do not depend on the heap, so ending the object changes nothing; code that compares them is still reported (`lifetime`). It is what the base does for two elements of a
freed array (`fr1.c`, `fr5`), and 0065 item 7 makes an ordering in an annotation a statement with no use. Two additions: a sentence on `memory.adoc` ("an ordering in an annotation does not
say that the object still lives"), and a test of the fail-closed side only (code that orders two members after `free`: `lifetime`), as 0065 did for question 529, so that a later (b) or (c)
changes no expectation. The test can come with 1L. *Alternative:* (c) closes arrays too, but changes older programs and needs a whole-tree comparison: his to choose.

**3. The split of the contract test.** *Fails closed (no verdict).* **Settled for `v6` only: older, a note for the join is enough. Not determined for calls that pass members:** S1 names the two runs. The split itself is
fine: same calls and arguments, no `expect:` line changed.

**4. The pages.** *No soundness content.* **Settled: true against 1a to 1e as amended, and plain enough.** Yes, a page says it: `memory.adoc`, the paragraph after `pointer_order_members_error.c`
("the parameter may point into the same object, so `!(p < ga)` is reported"). Add S2's sentence on ended objects. Small: the bullet "Everywhere else" would by its letter give a `keeps`
clause's kept statement C's order, while 1c gives it today's; no accepted program can tell the two apart, so it may stay.

**5. Does `src/` go beyond the record?** *No soundness content found.* **Settled: no.** I read the whole `src/vir` and `src/viper` diff and all 580 lines of `selftest_cases125.inc`, which Audit P had not. The cases state 1a, 1c, 1d and 1e as
written, each verifying case beside failing ones, with a check that `rank` is declared once, only when used, and stands in no axiom. No `inhale`, axiom or trusted row is added.

## Checked
- In the sources: the index equals the candidate `c38ecbe5d0` but for `differential.md` and the backend's report 4 (both documents); the src diff; the pages; the flips; the tests I name; the base's and p1's raw refusals; the slow-contract outputs.
- From reports, not re-run: every Silicon outcome, the 19,893-program regeneration, `paircheck.py`'s counts, the `keeps` probes.
- Of Audit P's "Not reached" list: still open are realloc, an ordering in a function that a quantifier names, and C++20 for its eight C23-only probes. None holds this commit.
- I ran `git write-tree` once to compare the index with the candidate; it gave the candidate's own tree and changed nothing.

## Needs
1. `S/chk1/steps.txt`, complete and green.
2. `run_contracts.py` at levels 1 and 2 over the twelve programs of B1.
3. `w1_nb6.c` and `w3_either6.c` on `frozen/base`, 600 s, on the lane.
If all three come out clean, commit without another call to me.
