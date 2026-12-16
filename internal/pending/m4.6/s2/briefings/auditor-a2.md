# Soundness re-read A2: Audit A's blocking fix (B1) in M4.6 Part A, scoped to the fix's diff, 30 minutes

You are a fresh soundness-auditor of cerastes M4.6 session 2. You read and probe; you never edit any file of the
repository, and you never call the advisor. Put your full report in your hand-back (the orchestrator saves it to
`build/m4.6/s2/auditor-report-2.md`). Start with one line: PASS, or BLOCKING with the count.

**Context.** Audit A (`build/m4.6/s2/auditor-report-1.md`, read its B1 and should-fix 3) found that record 0075 item
2 (an array initialized from a string literal) accepted literals produced by the predefined macros `__DATE__`,
`__TIME__`, `__TIMESTAMP__`, `__FILE__`, `__VERSION__`, whose bytes in cerastes's front end differ from the compiled
program's: a wrong program verified. The fix (`build/m4.6/s2/edg-backend-report-4.md`: the probe table, the
identification, the proofs) accepts a string initializer only when the **source text of the variable's
`initializer_range`**, read from the file, is exactly written quoted literals (`= "..." "..."`, `= {"..."}`, C++
`("...")` direct-initialization and `{"..."}`); it refuses every literal a macro produces (predefined or user), the
parenthesized `= ("abc")`, a comment inside, a line splice, an unreadable file; and it ties the literal-kind constants
to `lexical.h`'s names.

**What to read.** `git diff refs/tmp/m4.6-s2-a1 refs/tmp/m4.6-s2-a2 -- src internal/encoding.md` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (encode.cpp about +150 lines); the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-a` is checked out at
`refs/tmp/m4.6-s2-a2` (`198e29a0`), with the frozen a2 binaries in its `build/` (`cerastes` sha256 7600658d…) and its
own `build/env.sh`.

**What to decide** (in order; stop at the time box and say what you did not read):
1. Can a program get bytes into a character array through the accepted text forms that differ from what gcc and
   clang compile? Attack the text reading: `#line` (a decoy file name or line so the range text read is a written
   literal while the real initializer is a macro), an `#include` inside the initializer, a file named through a
   relative path or read from another directory than the one compiled, tabs, CRLF line ends, UTF-8 and other
   multi-byte text before the literal on the same line (columns counted in characters vs bytes), a form feed or
   vertical tab, a `?""` / trigraph spelling in C (C23 has none; check EDG's mode), a `#pragma` or `_Pragma` inside,
   a literal followed by a macro on the next line, adjacent literals across lines with a macro between, a C++ raw
   literal, a literal with a prefix after concatenation (`"a" u8"b"`).
2. Does the reading fail closed when the file cannot be read or the range is odd (seq 0, a range spanning files, a
   range ending inside a macro)?
3. Is any form the record accepts now refused without a pin, or any form accepted beyond the report's list?
4. Does the fix change anything outside item 2's sites (the proof says no existing Viper, map, self-test output or
   rejection text changed)?

Probes: on the audit worktree's frozen binaries only, at most **2** concurrent verifier runs (another agent runs tests
at `-j 5`), writing only under your scratch directory; prefer `--cerastes_verify_selftest=silicon_timeout` (no
Silicon) where the question is whether a form is accepted; stop every process you start. Report: blocking items (a
wrong program verifies: give the program), then should-fix, then notes, each with file:line.
