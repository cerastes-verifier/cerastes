# Counsel report 2 (S18 session 1), the checkpoint before Commit 1: **proceed after the changes** (documents and message only; no code, test or `expect:` line)

**I did not run the binary, so question 1 is not answered in the way you asked.** My role forbids `cerastes verify`, with or without the no-prover hook. I read each sentence against the code at `c0a3ea0d55` and against runs already recorded: `S/c1/rej-out`, the harness on h1c, and the audits' probes. `src`, `include` and `scripts` are identical in C1 and snapshot h1c. What still needs a run is under "Needs".

I found no wrong program inside item 29's claim that is accepted.

## 1. The page (`verifying.adoc`, "Includes first")

1. **Blocking: a false category.** "Everything else there is rejected at its line (`cerastes-unsupported_annotation`)". Older gates answer first with other categories:
   - `#line` gives `line_directive_in_verify`, `#pragma pack` gives `unsupported_declaration`, `#pragma STDC` gives `unsupported_pragma` (test-mutator report 1, "Forms that are refused already").
   - Live text gets one report, at its first line, not one per line (`judge_live_text`).
   - Suggested: "Everything else there is rejected, a directive at its line and your own text at its first line (`cerastes-unsupported_annotation`, unless another rule rejects it first), whether ...".

2. **Blocking: a false sentence about a header's end.** "A header is also rejected ... when it ends in the middle of a declaration".
   - `include_stream` judges brackets and the last token only where the output **last** leaves a user header.
   - The commit's own verified test contradicts the sentence: `own_text_x_macro_in_header.c` reads `own_text_colors.def` in the middle of an `enum`, inside a header.
   - By the same code, a header that opens a declaration and a next header that closes it are accepted. That is sound, since both files read the same text.
   - Suggested: "Your includes are also rejected, at the `#include` concerned, when the text after them could finish what a header began (a declaration, a contract or a macro call), ...".

3. **Blocking: a misleading way out.** The bullet for `LOG_MODULE` and `FOO_IMPLEMENTATION` follows "every file includes the small one".
   - `FOO_IMPLEMENTATION` belongs in one file only; in every file it defines the functions repeatedly.
   - `LOG_MODULE` differs per file, so each file gets its own small header. Two such headers with `#define N 3` and `#define N 4` above the same `cap.h` rebuild this section's hole, inside what item 29 still trusts.
   - Suggested addition: "If the small header is not the same in every file, no contract may depend on the macro: cerastes does not compare the files (the known gap below)."

4. **Should fix: the `#define` bullet is incomplete.** Two more cases are refused:
   - a name that a header only builds by pasting (`own_text_define_pasted.c`);
   - a name in a `-D` option's text (`own_text_command_line_defined.c`).
   - Suggested: "... holds or builds with `##`, system headers (their comments too) and the text of a `-D` option included, ...".

5. **Should fix: the data-file bullet.** "Not supported yet" hides a way out. By the code, the whole initializer with its `#include` can stand in a header. The enumerator form is tested; the initializer form is not (probe 1). Record item 30's "none before M8" has the same fault.

6. **Should fix: the known-gap paragraph.** Until Commit 2, a structure that each `.c` file completes for itself is also a gap (your `orch/p1730` pair verifies). The page says so only further up, in "The single-unit assumption" (`<<one-unit>>`). Since each commit is a split point, add a pointer to it now.

7. **Note: text in a skipped group.** `#if 0` text above the includes is accepted; "may hold only" says otherwise. The error is in the harmless direction.

8. **Note: the second example.** It shows only an include path, so the reader never sees the small header. Showing `own_text_config_wrapper.h` would help.

**Sentences the sources support:**

| Claim | Evidence |
|---|---|
| Accepted: includes, conditionals, `#error` in a skipped group, `GCC diagnostic` | `own_text_conditional_include.c` |
| Accepted: `#pragma once` | H-R2's `O_once.c` |
| Accepted: an unused `#define` | `own_text_unused_define.c` |
| A header without a contract is refused too | `own_text_data_include.c`, `own_text_x_macro.c` |
| `_GNU_SOURCE`: refused, its way out, and system headers only | the three `gnu_source` and `feature_header` tests |
| `-D_GNU_SOURCE` refused | edg-backend report 1, line 13 (run on the base) |
| `N` in glibc's `<string.h>` | line 121 of the file; the report names line 46, a comment |
| `extern "C"` and namespace: refused, and their way out | their tests |
| The verified file read again, and both builtins | their tests |

## 2. The commit message and the record

9. **Blocking: the title claims too much.** "Nothing that a .c file writes reaches a header of the program" is not true before Commit 2, which covers a completed structure, a bound and `noreturn`. Suggested: "Nothing that a .c file writes above its includes reaches a header of the program". The list also omits `#error`, `#warning` and the two pragmas.

10. **Blocking: a wrong account of the fixes.** "Both are closed by the front end's own line, ..." is untrue of Audit H's hole. That one was closed by the narrowest range, with only `#if`, `#elif` and `#include` lines exempting a call (`narrow_directive_end`, `evaluated_by_directive`; record N2 (i)). The three measures you list closed H-R's hole.

11. **Note.** "(both languages, native-ok)": several tests are for one language, and `native-ok` stands only on the verified ones.

12. **Should fix: record item 25, "Reports".** A file that is opened again is reported **alone**: `run()` stops after `judge_reopened()`. The text reads as if the other reports still came.

13. **Note.** The commit also changes item 27, citing Audit H2, whose report is not in this commit. Say in the message that item 27 is Commit 2's and not built yet.

Otherwise I found items 25, 26 and 28 to 30 carried by the code and the reports. `__TIMESTAMP__` is no hole: EDG takes the time of the current file, not of the primary one (`macro.c:6971`).

## 3. Is anything missing?

14. **Nothing that blocks.** Each kind of §2 H1 has its must-fail test, and the plan's must-verify forms are there. The two exceptions are an own enumerator and an overload above the include. Item 8 refuses both already (test-mutator report 1), so no new test can pin H1 on them. List them as a deviation.

15. **Note.** No committed test holds `#pragma once` or a live `#warning` above an include, though the page names both.

16. **Should fix: a compiled program is in the commit.** `internal/pending/s18/s1/hr-pair/ab` is a 15,848-byte ELF file, and `s.sh` beside it is empty. Drop both.

## Checked

- **C1's own rejection run:** all 99 outputs of the new rejected tests carry exactly their `expect:` lines.
- **The diff:** no existing test or `expect:` line changes; no `inhale` or `assume` is added; the message has no Claude trailer.
- **The proofs:** `c1-proof.log` ends with every step at rc=0. The comparisons show 0 test files changed, 0 texts differing, and 103 more rejection lines (9,534 to 9,637).
- **The audits:** H and H-R were blocking and are fixed; H-R2 passed on h1c.
- **Taken unverified:** the `run_contracts.py` result (only the state log has it) and the harness count of 233 (from the report).

## Needs

Runs for you or an implementer, on `frozen/c1` with the no-prover hook:

1. A header with `static const int t[] = {`, `#include "table.inc"`, `};`, and a `.c` file that reads `t[0]`: accepted? If so, finding 5's way out can go on the page.
2. `#warning text` (live), then a user include: accepted?
3. `#pragma once` at the top of the `.c` file, then a user include: accepted (as on h1c)?
4. `begin.h` holding `enum e {` and `end.h` holding `A };`, included one after the other: accepted, as finding 2 says?
5. `-D_GNU_SOURCE`: refused on C1 as on the base?

After the edits, only `scripts/build_docs.sh` and `check_doc_examples.py` need to run again. The code and the tests stay as proved, so the regeneration and the rejection proofs stand.

I wrote nothing in the repository. This report is for you to save as `counsel-report-2.md`.
