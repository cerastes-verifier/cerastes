**Proceed after the changes** (findings 1 and 2 before the full check; all changes are text, no code). Questions: A and B settled, C answered by the findings; 0 are the owner's. The close itself still waits for acceptance 5.

## Questions

**A. Closing with the audit's four blocking items listed.**
- Soundness: no soundness content. `cerastes verify` never reads the header; the four forms stop or crash a test build of a correct program.
- Ruling: **settled: listing is enough, no question before the close.** Log it as **1313** in `internal/questions.md` (alternatives and home as below), and name 1301 in the status entry's Outcome.
- Why: the plan the owner approved says it (§2: "If the sweep or the audit finds another, it is fixed or listed"). The rule "false after an unknown is not reported" is kept. But the option he chose reads "a correct program is never stopped" (`questions.md:4133`), and that sentence is no longer true: he must read so in plain words, not find it under "What a user should know".
- "Rare" has better support than the brief gives. My text search over all tests and doc examples, with or without a `main`, finds no division by a sequence's length, no base case `== 1`, no `typeof` of `cerastes_old`, and no overloaded pure function in a `verified` `.cpp`. The tail call is different: any recursion with a postcondition has the form, only the depth is rare.
- Alternative: hold the close for his word. It buys nothing: the opt-in is new and off by default, and he can reverse the listing later. Home: M8 ("From S17") for sequences and `old`; the overload and the tail call come from C++26 and g++ and have none.
- Agrees with the recommendation: yes, with 1313 and finding 3.

**B. The deviations.** Settled: none is more than a deviation; joining Commits 1 and 2 only gave up a split point. Three changes to the list:
- *Deviation 1 needs its price.* Under the plan's design (length and elements as unknowns) both reproduced programs of blocking item 2 would pass: `100 / unknown == 50` is unknown, and `len == 1 ? ...` takes the base case. The empty sequence, which my first call asked for, makes them crash. It is still the better rule (`len > 0 ? recurse : 0` would never end), but say that one form was traded for another. By reasoning, not run.
- *Add:* Commits 1 and 2 joined (the draft lacks it); the direct-include pin is in `scripts/test_run_contracts.py`, not under `tests/annotations/negative/` as §3 says.
- Fill @@EXPECT@@ with each new test whose `expect:` line was corrected after its first run (question 160), or "none".

**C.** See the findings.

## Findings

1. **Blocking (text). The page still makes the promise the audit refuted.** `ordinary-compilers.adoc:286-287`: "So a program that `cerastes verify` accepts is never stopped for a value that nobody could compute." Audit 1, item 2, called this sentence false; the paragraphs added below it do not repair it. Suggested: "So a condition is never reported because of a value that nobody could compute. Such a value can still end a correct program in another way, by a division by zero or a recursion without end: see below."
2. **Blocking (text). Record 0008 item 6 contradicts itself.** Line 228 says no clause is reported for a verified program, because without a mark every operand has its real value; line 237 names two clauses that are reported without a mark (the overload, the type of `cerastes_old(e)`). Add "but for the two forms named below" to the first sentence. The same promise stands in `include/cerastes_run.h:7-8` ("is not stopped"): soften it in the same edit, comments only, and compare the preprocessed text with b2631ee0 again so that the sweeps stand. Leave `cerastes.h` alone, or run 3 is owed again.
3. **Should fix, status draft.** (a) "no change of the header closes them": the auditor says that for items 1 and 3 only, and see B for item 2. (b) "three forms compile and are not checked": the record and the page say four (the null comparison under optimization is missing). (c) The list of correct programs that can be stopped lacks the recursion over a non-empty sequence, the type of `cerastes_old(e)`, and what record item 6 leaves behind an unknown. (d) "GCC's option that checks contracts in the caller crashes on ours": only where a file calls a function that it also defines (re-read, item 1).
4. **Should fix, status draft and record line 261: the sweep is described too widely.** "All 664 ... built with and without the define and run" is not what `results.txt` shows: 29 do not link even without the define, 635 ran at level 1 and 302 at level 2, and 484 and 234 of them evaluate at least one clause. Give these numbers: they are what "never a false stop" rests on.
5. **Should fix, page line 329:** `-fcontracts-client-check=pre` checks preconditions in the caller "instead". `g++-16 --help=c++` says the check in the definition stays on by default: write "as well".
6. Note. `internal/notes/m8.md:910`, "59 of the 121 programs tried crash": I found the script and the list (`tmp/one.sh`, `tmp/list`, 126 lines) but no output, and the earlier text said "about a third". Keep the output or drop the number.
7. Note. AddressSanitizer ran with 16.0.1 only, at `-O1`, leak check off; the audit's 644 of 693 ran on the first snapshot's header, and its report shows no 16.1.0 run of it. One clause each in the record.
8. Note. The page's table of predicates omits `cerastes_owns_vlibc_block`, which `memory.adoc` documents.
9. Note, for the full check. The stage passes with a note when `build/env.sh` names an older GCC. Quote its line from the log ("102 passed, 0 failed"), not only "all green". `plan.md` already says "done": take it back if the check is red.

The sentences newer than the auditor's re-read (record items 3 and 10, the page, m8) otherwise follow his report.

## Checked
- In the sources: the plan, state log, both audit reports, il-analyst 1 and 2, test-mutator 1, 4 and 5, Step 0, `results.txt`, the whole diff of the record, page, notes and wiring, `cerastes_run.h` in full, the first half of `run_contracts.py`.
- By command: no file under `src/` or `third_party/` changed; no line removed from an existing test or example, so no `expect:` line or golden moved; `cerastes.h` is d987f609, as in run 3; `cerastes_run.h` differs from the audited b2631ee0 in two comments only; neither commit message has a Claude trailer.
- Taken from the logs, not seen: run 3 (15,534 identical; one line of the state log), the box's 180 passed, the last lane run with 16.1.0.

## Needs
- Run 3's raw end (the `vprdiff.py` summary and both `.sha` files, on clang4 under `~/cerastes-s17/base/build/`) copied to `internal/pending/s17/` before the lane is deleted: it is the only proof of acceptance 1 for the Viper.
- The full check's result on the commit that carries findings 1 and 2.
