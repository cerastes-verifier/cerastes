# Counsel report 1 (S18 session 1): 3 questions answered, 0 sent back; go on with (a), (b) and (c), with the changes in "Findings"

I also read the fix as it stood in the working tree at 11:33 (`src/driver/two_readings.cpp`, `src/backend/pp_scan.cpp`). It already has `m_cut` and `one_reading()`. All probes used `frozen/h1b` with the no-prover hook. I did not run the new build.

## Questions

**1. Do (a), (b) and (c) close the family?**
- **Soundness first:** unsound today, fails closed after.
- **Answer: settled.** "(a) to (c) close the family for every use of the scan above the last include. One use still accepts on the scan's word alone, the name of a `#define`; it is to be compared with the front end's record (finding 1)."
- **Why, use by use** (function names in `two_readings.cpp`):

| Use | Can it accept by a misreading after the fix? |
|---|---|
| `include_at`, giving the cut | No. The cut is `m_cut`, from the front end's line. `m_last` now serves the report texts, the test that it is an `include`, and one skip in `judge_directives` (itself only). |
| Cross-check with the output's return marker | No. A mismatch ends in exit 3, and `m_cut` takes the later line. |
| `definition_at` over `primary_macro_lines` | Only in part closed: it compares the line, not the name or the kind. |
| `judge_directives`, accepted names and pragmas | No, by (b). A second directive within the include's lines is now judged too. |
| `judge_defines`, (i) and (ii) | It takes the **name** from the scan, and nothing compares it: finding 1. |
| `evaluated_by_directive` | No. By (c), an exempt call starts and ends on one logical line, so no `#include` fits inside it. |
| `include_line_for`, `include_before`, `include_line_of` | No. They only choose the line of a report. |
| `pp_identifiers` and `pp_raw_scan` over headers and `-D` | No. The union only finds more names, so it only refuses more. |
| `judge_reopened`, which runs before `one_reading()` | No. It uses the scan only for a line, and always refuses. |

- **Not `IncludesFirst`'s own scan, but the same kind:** `include_stream` splits the output with `token_end`, which also reads `0'$` as one number. N1, N3 and the bracket count rest on it. I found no accepted program: in a header's live text the front end refuses `0'$(` itself (error 2629; tried in an enumerator and in an attribute's argument). Note only.
- **The alternative:** drop the wide-separator reading from the directive scan and keep only (a). It accepts a little more. I would not take it: the front end's own lexer reads `0'$` the wide way in live text (that same error 2629), so "no compiler's reading" is not true everywhere.

**2. Which line is the front end's, for an include over several lines?**
- **Soundness first:** fails closed.
- **Answer: settled.** "It is the directive's **last** physical line, with the comments and splices behind the header name; only the directive's own text can stand between its `#` and that line."
- **Why:** `proc_include` (EDG `preproc.c:1390`) reads past the name and the trailing comment before it pushes the file. The file's record starts at `seq_number_last_read+1` (`lexical.c:8294`), and `collect_include_files` takes the line before that.
- **Probes:** the output's return marker was the last line plus one in all seven forms: a comment behind the name, before `include`, or before the `#`; a splice before or behind the name; a spliced `//` comment; a computed include.
- **Consequence:** the front end's line is never above the `#`, so the cut can only judge more, never less. Most forms with an open comment behind the name are refused earlier by 0074 item 18.
- **The alternative:** cutting at the `#` line is what failed.

**3. Would (b) refuse an ordinary program?**
- **Soundness first:** fails closed.
- **Answer: settled.** "No ordinary program: only a number followed directly by `'` and then `$`, a byte from 0x80 or a universal character name, where the text after it holds a comment's opener or the like."
- **Why:** the four readings are two choices.
  - *An unterminated quote runs to the line's end, or stands alone.* This cannot newly refuse anything: an unterminated quote is refused today anywhere in the file, also on an `#error` line and in a skipped group (0074 item 18; probed).
  - *A `'` after a number and before `$` and the like continues the number, or does not.* Only this choice is left.
- **By form:**

| Text above the include | Today (h1b) | Under (b) |
|---|---|---|
| `1'000'000`, `0xAB'CD` in C++ | accepted | readings agree |
| Apostrophe in a `//` or `/* */` comment | accepted | readings agree |
| `'a'`, `'\''`, `'"'`, `'/*'`, `L'é'`, `"5'€"` in a `#define` | accepted | readings agree |
| `#error you can't ...`, or an apostrophe in `#if 0` text | refused already | no change |
| `0'$'` alone | refused already | no change |
| `0'$ /* '` | **accepted** | **refused** |

- In `tests/`, `doc/` examples and `include/`, the committed files with such a number are all negative tests. The last row meets three of your drafts (finding 2).

## Findings
1. **Should fix, before the re-read.** Compare the name and the kind, not only the line. The front end records every effective `#define` and `#undef` with its name (`macro.c:10769`, `preproc.c:1005`; an `#undef` of an undefined name leaves no record and does nothing). Let `primary_macro_lines` (`macro_channel.cpp`, about line 696) carry `macro_name_of(m)` and `is_undef`, and let `definition_at` ask for the same name and kind. Then (i) and (ii) no longer rest on the scan's own reading of a name, also where all four readings are wrong together.
2. **Should fix: three uncommitted drafts change under (b).** Do not edit their `expect:` lines to fit; change the programs. By reading, not by a run:
   - `tests/annotations/own_text_literal_in_define.c` (`verified`) would be refused at its include, L7. Write the literal as `'/*'`: h1b accepts that define in C and C++.
   - `negative/own_text_literal_hides_comment.c` (`@ L8`) would report at L9, the `#include` that one reading loses, because `one_reading()` returns before the live text is judged.
   - `negative/own_text_skipped_literal_hides_comment.c` (`@ L10`) would report at L11 for the same reason.
   - B1's end-to-end pin is then the C++ raw-string pair, on which all readings agree. The `0'$ /* '` forms become must-fail tests of the "two readings" refusal, beside the auditor's `#define`, `#undef` and `DROP(` forms.
3. **Should fix, text.** The report stands at the first directive line that differs, but the literal stands on an earlier line, so "this line can be read in two ways: write the literal otherwise" points at the wrong place. In `pair/a.c` it would name line 3; the literal is on line 2. Suggested: "whether this line is a directive depends on how a literal above it is read (a `'` directly after a number and before `$` or a character outside ASCII): put a blank between the number and the quote". The blank works: that form is accepted in the draft and judged correctly in `a_ctl_blank.c`. Record item 25 quotes the old text, so change both.
4. **Note.** After `include_at`, you could also require `m_last->include_end_line == recorded_line`, else "write it on one line". It ties the scan's line numbers to the front end's exactly. By reading, it holds for the over-lines forms h1b accepts; try it on them first.
5. **Note.** Pragmas, `#include_next` and `#embed` above the cut are still seen by the scan alone. With (b), only a misreading shared by all four readings could hide one. The two audits' probes found none; say so in the record rather than claim a cross-check.

## Checked
- **In the sources:** record 0076 items 25 to 30; auditor reports 1 and 3; all of `IncludesFirst`, `include_stream`, `read_identifiers`, `note_directive` and `collect_include_facts`; EDG's include, `#undef` and file-record code; the live diff against the audited snapshot.
- **By probe:** about 35 small programs in my scratchpad.
- **Taken unverified:** the auditor's two real proofs of `pair/`, and the corpus counts.

## Needs
Runs for the implementer, on the new build with the no-prover hook:
- `auditor-hr/pair/a.c`, and the auditor's accepted `p/q5_*` and `p/q6_*` forms: all refused.
- The three drafts of finding 2, before and after their programs change.
- The over-lines includes: a comment before `include`, a comment before the `#`, a splice before and behind the name, a spliced `//` comment: still accepted.
- The 238-run corpus: no new refusal.
