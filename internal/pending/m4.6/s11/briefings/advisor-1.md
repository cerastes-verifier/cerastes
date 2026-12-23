# Advisor brief 1 (M4.6 session 11, the final session of the row): the record's checkpoint before code is committed

**Session:** cerastes M4.6 session 11; worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. The plan: `internal/handoff.md` §3 (question 679 (a) and its list), over
`.claude/plans/m4-6-chars-and-strings.md` (§7 to §9). State log: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/orchestrator-state.md`. Your report:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/advisor-report-1.md` (write it, and hand back the same). Kind of call: a checkpoint (the record amendment) and three questions.

**What is asked of the checkpoint.** Decision 0074 item 18, the two new paragraphs (`git diff internal/decisions` in the
worktree: "Shapes read otherwise than the compilers read them", "The rule for them"), and the sentence changed in decision
0011 item 4. Is the rule sound as stated for what it claims, is the claim honest, is anything the front end, gcc 16 or clang
21 reads in another way (from your knowledge of their lexers) still missing? The evidence so far:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/il-analyst-679-report-1.md` (a model of the first draft, 28,000 generated files per language, four holes found; F1 to F4 are now in
the record as (4)); Audit A3 (`internal/pending/m4.6/s10/audits/auditor-report-a3-1.md`). EDG's source: `third_party/edg/src/lexical.c`,
`preproc.c`. A stronger generated comparison and the build are running now; the audit (a fresh auditor) comes after the build.

**Q1 (unsound today; both options fail closed). The rule's form.** The owner's answer (a) to question 679 approved refusals of listed
shapes: a lone carriage return; `/*` after a header name or on a `#warning`/`#error` line; a backslash in a quoted header name; a digit
separator in a skipped group; a byte from 0x80 glued to a name if cheap. My draft instead compares five readings of where each
line ends and refuses a file only where they differ. It covers those shapes and the siblings `<a'b> /*`, `#pragma mark ... /*` and raw
strings, and it accepts what every compiler reads alike (`#include <stddef.h> /* a comment over lines */`, `#warning x /* closed */`,
`1'000'000` in a skipped group), which the literal list would refuse. Options: (i) the comparison (recommended); (ii) the literal list,
wider refusals of ordinary code and no cover for siblings; (iii) both.
**Q2 (unsound today). Shapes outside the approved list, found this session:** a null character (hides `#embed` from record 0075 item 10
(h)'s refusal; reaches Viper), `#include "a\"b"` without any comment (EDG and gcc include one file, clang another; reaches Viper), the
`#pragma mark` line, and (4) (a) to (d). Options: (i) refuse them here, logged for the owner's review (recommended: all are refusals of
text no ordinary program holds, in the same function, found by this item's own evidence); (ii) state them as open for M8.
**Q3 (fail closed). The diagnostic:** a new tag `ambiguous_source_text` with its own message (recommended: the message of
`preprocessor_scan_incomplete`, "could not all be checked for __COUNTER__ and _Pragma", would be false for a shape that verifies a wrong
program with no macro), or the old tag. The existing `0$'x'` refusal keeps the old tag and its tests' expectations.
None of the three blocks the build now running; each would change it if you answer otherwise.
