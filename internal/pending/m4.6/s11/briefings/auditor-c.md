# auditor-c (M4.6 session 11): re-read of question 683 after Audit B, build c3c, 45 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11`). You cannot write in the repository: your report goes to a scratch file; hand back its path, the
verdict (PASS / PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. Never call the advisor. Machine share: 2 processes, hook runs (`--cerastes_verify_selftest=silicon_timeout`), at most 3 full `cerastes verify` runs, no
`run_tests.py`. Other sessions' java/z3 run here: leave them.

**What came before.** Audit B (`$S/auditor-report-b-1.md`, part 2) read question 683's item in full on c3b: blocking on H1 to H4. Its "Nothing else found" list needs no second look. c3c replaces the list of bad shapes by what is
accepted. The rule: decision 0011 item 4, last sub-item, (a) to (g) (working copy of the worktree; committed text of 0074 item 18). The build `$S/frozen/c3c`, sources `$S/c3c-src/` (`diff -ru $S/c3b-src $S/c3c-src`), the implementer's report
`$S/edg-backend-683b-report-1.md`.
1. H1 to H4 on c3c (probes `$S/audits/b/`), and further shapes of the same causes: a macro's name, a constant, an assertion or an include name that is formed or reached in a way the acceptance does not see: read the ACCEPTED forms as positive
   identification ((f): a system function-like macro with one plain number, an object-like system macro; (g): object-like macros down to one plain string; (a): a written call; a program macro read by a system condition).
2. The order at the last gate after the change, and that no refusal of the base disappears.
3. Over-refusals: an ordinary program with common system headers and feature-test macros (`_GNU_SOURCE`, `_POSIX_C_SOURCE 200809L`, `_DEFAULT_SOURCE`, `NDEBUG`, `_FILE_OFFSET_BITS 64`, `-D` macros with numbers and strings) must pass: try 20 of them.
4. The record's and the page's text (doc/modules/ROOT/pages/verifying.adoc, "Preprocessor constructs that compilers evaluate differently") against the code.
A shape older than the session that is NOT of these causes: report it, say so, and do not hold the item for it unless an ordinary program meets it.
