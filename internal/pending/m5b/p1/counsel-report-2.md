# Counsel report 2 (2026-12-26): the checkpoint after Step 0

**Proceed after the changes** (findings 1 to 3 below). Two go to the owner (1604, 1605), finding 2 is settled, the split point is agreed. `W` = the m5b worktree.

## 1604, the second line of the two decltype files
**Soundness:** fails closed: both programs stay refused at the same line (#1867; edg-backend-e-report-2, "Outcome").
**The owner's** (invariant 1). No timer default: an existing `expect:` line waits for his word (handoff §4). I agree with asking to drop the line in both.
**Put in the same message:**
- EDG's error stops the run before cerastes's checks, so the second line cannot be kept without leaving the test red.
- The approved flip of `reject_pragma_gcc_diagnostic.c` also gets a new name, `// expect: native-ok` and `twin-exempt`, because the harness requires them (test-mutator-report-1, line 17). That is stricter, but it is not in §1's table.

`flips.diff` rightly leaves the two lines in place. Their `Pins:` texts ("then the walker's refusal of the error node") become false with the first line's flip.

## 1605, the two newly accepted forms
**Soundness:** no wrong verification known. (b) is the closed side; (a) opens nothing the record excludes.
**To the owner, as scope; I support (a).** Reason to give him: the filed rules already take the forms. 0044 item 6 makes `S{...}` a value, 0063 item 13 makes `f().a[i]` an `ElemValue` with one `out-of-bounds` obligation, and 0063 item 14 covers `sizeof` of an array member. The pin refused them only because EDG gave the subscript another shape (now `is_xvalue`). So no rule text changes, and (b) would be new code against the record. For the same reason (a) may be the default after 15 minutes, provided the new tests give their expected results; if one does not, (b).
**Three corrections to the brief:**
- **Do not simply drop the sentence at memory.adoc:537.** The limit still holds for a call's argument: `int v = first(S{{2, 3}, 6});` meets the refusal at encode.cpp:44122 (read, not run; probes9/m2.cpp is the program). Say that such a temporary as a call's argument inside an initializer is not supported, and that reading an element of it is.
- **More positions open than the two forms suggest.** `case T{{4, 5}}.a[1]:` and an array bound went from refused to accepted (auditor/probes7: j13, j10). A `static_assert` may have too: its probe, j12, also holds the `sizeof` form, so it does not tell. Name them to him.
- **Braces are treated unevenly.** `T{4, 5}.a[1]` stays refused, `sizeof(T{4, 5}.a)` is now accepted (probes8: k01, k21). Strictness only, no soundness content; one line in the table.

**Tests to write:** must-verify with a symbolic index and a two-member structure (`S{{1, 2}, 3}.a[i]`); must-fail for the index at the bound and for a wrong element value; the `sizeof` pair with a wrong value. I would add one `rejected` pin for `int *p = T{{4, 5}}.a;`: the merge changed how EDG treats this base.

## Finding 2 of Audit C, the lambda signature check
**Soundness:** no content for a verdict today; it is a second net. Keep the branch.
**Settled:** "The self-test hook also fires the lambda-signature branch; `annotation_substitution_error` returns to `SELFTEST_ONLY_TAGS`." Test mechanics, no `expect:` line.
**Traps:**
- **The early return hides it.** annotation_checks.cpp:869-881 returns when the attribute already reported a substitution error, and the hook injects two into the first annotation. The lambda must stand in a later annotation, after the existing two functions in `SOURCE` (test_run_tests.py:21312), so that the "first tree" hook of expr_tree.cpp:595 does not move.
- **Inject at the detection.** Make one parameter type read as an error type inside the loop, instead of setting `bad` after it; otherwise the test proves only the report.
- **Both type branches print "(error type)".** Raise the count at :21361 from 2 to 3 and check the third one's line.
- The hook lowers the shared-expression budget to 1 (:846): no folded constant in the lambda.
- Update tests/README.md:564-577 and the comment at test_run_tests.py:21354.

This edits a file that Audits V and G are reading in the frozen c1a: hand its diff to the re-read.

## The split point
**Agreed.** Plan §3 says so: "an `expect:` line waits for his word, the rest goes on". Hold the commit only. Do not commit the pin with the two tests red or left out, and do not give S15's session a hash before then. The regeneration and the rejection proof do not depend on his answer; run `run_selftests.py` once, after the last edit.

## Findings on Step 0
1. **Should fix, before the table is filed:** comparison.md cites `il-analyst-2-report-1.md` for the causes, and that file does not exist. The state log (15:17Z) says the causes are the rehearsal's until confirmed. Audit C confirmed rows 1, 3, 4, 7, 8 and 11 by build. For row 9 it found `dff5527ddb` enough. It isolated no commit for rows 5 and 6 (only builds `r0` to `r1`) and did not isolate row 12. Wait for the report, or mark those causes as not confirmed.
2. **Should fix:** the page sentence of 1605, as above.
3. **Should fix:** `flips.diff` keeps the `c-only` reason "has no EDG diagnostic" in `reject_qualified_pointer_{init,arg}.c`, which is false after the flip (Audit C, finding 3).
4. **Note:** `internal/notes/m5b.md`:149 still holds the rehearsal's table. Plan §3 asks for its replacement by a documents commit; it can go once finding 1 is closed, without the owner's word.
5. **Note:** the plan's must-verify for `GCC diagnostic ignored` cannot be a positive test (`_NEUTRALISE_RE`, run_tests.py). The mutator pins it inside `negative/pragma_diagnostic_forms.c`, where a refusal adds a report. That is enough; list it as a deviation.

**1603:** no change from report 1.

**Checked:** the plan §1, §3, §6; comparison.md; the reports of Audit C, edg-backend-E and edg-backend-G; `flips.diff`; the four decltype files; the encoder and annotation-check code cited; records 0044 item 6, 0063 items 13 and 14; Audit C's probe programs and its exit codes for probes7 and probes8.
**From the reports, unverified:** Step 0's totals, and Audit C's Silicon verdicts on the wrong programs of 1605 (I found no saved output for them; the new tests will be the evidence).
**Needs:** il-analyst-2's report on the causes.
