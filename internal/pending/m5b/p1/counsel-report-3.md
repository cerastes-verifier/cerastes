# Counsel report 3 (2026-12-26): before Commit 1

**Proceed after the changes** ((b) of question 5, and findings 1 to 3 and 5 to 7). 5 questions answered, 0 sent back. The proof was still running at 16:41Z (only its VIR self-test step was done, rc 0): not judged. `W` = the m5b worktree.

## (5) The empty chain: take (b), refuse it
**Soundness:** fails closed. I know of no program that (a) verifies wrongly.
**Settled:** "An operator event is accepted only when its chain is not empty and every position it carries lies in a system file that is neither `<cerastes.h>` nor vlibc's (record 0074, rule 2)."
**Why:**
- **By your own test, the program can have a part.** The event is recorded before the operand is read (`macro.c`, `record_operation_event`, then `scan_pragma_operator`), so in a header's raw `_Pragma(TEXT)` a program macro `TEXT` is in no chain. 0011 item 4's gate refuses that today. It sees macros only: if a header ended in a bare `_Pragma`, the program's own `("...")` after the `#include` would be the operand, with no macro and no scan hit [inferred, not run; I found no such header]. (b) does not close the same shape through a system macro.
- **It is the planned form.** Plan §2 V2: "Expected: its chain is not empty". Advisor, question 2: "Keep it only if T-E needs it". T-E has none.
- **It costs little.** In this machine's `/usr/include`, gcc and llvm trees, my grep found raw operators only in clang's GPU headers (`gpuintrin.h`, `amdgpuintrin.h`, `nvptxintrin.h`). macOS SDKs: not looked at. A header that has one is refused at its `#include`.
- **It gives the gate an ordinary test.** The scan does not read system headers, so a fixture header with a raw `_Pragma("GCC diagnostic push")` should reach the reporting half without a hook. Audit V found no program that did.

**To do:** the condition in `accepted_pp_event` (`pp_events.cpp:118`); a `system_fixture` header, its name in `SystemFixtureTests`' list, a `rejected cerastes-preprocessor_state_change` test at the `#include` (c23, c++20; twin `tests/memory/pragma_operator_system_operand.c`), one `EventsReaderTests` case; 0074 rule 2; 0011:641 ("so no test program reaches their reader" becomes false); `verifying.adoc` ("A system header's own ... are accepted": those its macros run). Then the final cut's proof, and the Opus re-read that plan §4 asks for every fix, on this diff only.
**The alternative, (a):** no loss known today, but the filed text then has to say that an empty chain is accepted; it does so now only by vacuity.

## (1) Is anything of Commit 1's list missing?
The listed tests, flips, guards, records and the pin's text are there. Missing:
1. **Blocking: `scripts/run_selftests.py` has not run.** Plan §5 puts it before Commit 1; every report lists it as not run. The same for `static-stages.sh` and `format.sh --check` on the final cut: the state log has a dry run, `static.log` only the docs check. The self-tests rebuild `build/`: no other build beside them.
2. **Blocking: `@PROOF@`** stands in `orch/c1-message.txt` and in record 0001's last line of the entry. Fill both from the final cut's proof, not from c1's.
3. **Should fix: questions 1600 to 1605 are not in `internal/questions.md`** (it ends the row at 1049). Records 0017 and 0074's texts, the notes and the message cite them, and 1604 is the owner's word for two `expect:` lines. Log his "B" and "A" and how the "A" was read (one letter for three questions).
4. **Note:** `error-messages.adoc` is on the plan's list and unchanged. It names no pragma and no front-end number, so I see nothing to change: list it as a deviation.

## (2) The audit findings against the filed texts
Every should-fix of V, G, R1 and R2 is answered in code, text or a test; of the notes, finding 5 is open. 0011, 0017 and 0074 match the code I read. Texts to correct:

5. **Should fix:** `verify_main.cpp`'s list of the hooks lacks `drop_pp_scan`, `refuse_pp_events` and `listing_failure` (R2, note 2). It is source, so put it into the same cut as (b).
6. **Should fix, the commit message:**
   - "1601 to 1605" counts 1603, which is Commit 3's.
   - "every attribute that the program writes is matched against the IL" says too much: a name on item 7's list is accepted without a match (0011, (a)).
   - "every pragma operator in which the program had a part is refused" holds with 0011 item 4's gate, not by the reader alone; its last paragraph says so, the bullet should too.
   - R1 did find a hole (the rewritten file); "nothing blocking" is right only beside the "Stated, not closed" sentence. Keep them together, and add (b)'s re-read.
7. **Should fix:** two kept reports in `internal/pending/m5b/p1/` are older than their originals: `edg-backend-h-report-1.md` and `test-mutator-2-report-1.md`. Copy them again.

## (3) Deviations: add these to your list
- The clause "one event of that name at that position" (0011 (b)), beyond the plan's V3, and its over-refusals (`attr_noreturn_macro_twice.c`; M5's templates).
- Four self-test hooks beyond the planned `list_events`: `unknown_event`, `listing_failure`, `drop_pp_scan`, `refuse_pp_events`.
- `reject_pragma_gcc_diagnostic.c` came back under a new name with `native-ok` and `twin-exempt`; `annotation_substitution_error` has no source test and is in `SELFTEST_ONLY_TAGS`.
- A skipped pragma refused in a file with blanks after a splice's backslash, or ending in a backslash.
- `error-messages.adoc` unchanged; the re-reads R1, R2 and (b)'s; the replaced agents.
- The operand limit of the chain, owed to the next fork session (m8.md).

If you take (b), the empty chain is no deviation: it is the plan's form.

## (4) Fit to commit?
Not yet; yes once 1, 2 and (b) with its re-read are done and the final cut's proof passes, with 3 and 5 to 7 in the same commit. Let c1's proof end as an early warning, but it does not prove the committed cut. At the commit: stage `third_party/edg` (the index still has `c8a18a5c47`), the deletion of `reject_pragma_gcc_diagnostic.c` and the `intent-to-add` files, then run `check_paths.py --worktree`, which was red only for that. S15's session gets the hash after the proof, not before.

**Checked:** plan §0 to §6; the state log; the advisor's report, Audits V and G, R1, R2, il-analyst-3, H and both test-mutator reports; the diff of the records, pages, `encode.cpp`, `annotation_checks.cpp`, `pp_events.cpp`, `pragma_gate.cpp`, `verify_main.cpp`, `diagnostics.*`. Every changed existing `expect:` line is in plan §1's table or 1604. No `inhale` or `assume` in the `src` diff, no file of `src/vir`, `src/viper` or the lint. The message has no Claude trailer. The submodule's checkout is `9a224d16f2`. Source, tests and scripts equal the snapshot; only 0011:641 and `m8.md` moved since.
**Not verified:** the agents' runs; the owner's answers (from the state log); `pp_scan.cpp`, `two_readings.cpp` and `selftest.cpp` (not read).
**Needs:** the final cut's `proof.log`; the output of `run_selftests.py` and `static-stages.sh`.
