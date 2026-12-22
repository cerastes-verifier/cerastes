# auditor-b (M4.6 session 11): a re-read of 679's fixes (30 minutes) and a full round of question 683 (60 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11`).
You cannot write files in the repository: write your report to a scratch file you can create and hand back its path, the
verdict (PASS / PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. Never call the advisor. Machine share: 2 processes; frozen
binaries with the regeneration hook `--cerastes_verify_selftest=silicon_timeout` ("Silicon did not finish within 0 seconds" = every
gate let the program through), at most 3 full `cerastes verify` runs; no `run_tests.py`. Two other sessions' java/z3 run here: leave them.

**What came before.** Audit A (`$S/auditor-report-a-1.md`, `-a-2.md`, probes `$S/audits/a/`) read question 679's item on builds c1 and c2 in full: blocking on B1 to B3
(accepted, fixed in c2d), B4 and N1 went to question 683. Its list "Read alike by all three" needs no second look; neither does the generated comparison
(`$S/il-analyst-679b-report-1.md`).

**Part 1: the re-read of 679's fixes, scoped to `diff -ru $S/c2b-src $S/c2d-src` (30 minutes).** The rule: decision 0074 item 18, "The rule for them", (2) (the `<` that is not first), (4)(c)
(delimiters, the raw string's end). B1 to B3 of Audit A, their probes on `$S/frozen/c2d`; a further shape of the SAME causes that still passes; an accepted text now refused beyond what the
record states (a raw string that holds a backslash-newline must stay accepted). Verdict of its own: 679's commit waits for it.
**Part 2: a full round of question 683 (60 minutes),** `diff -ru $S/c2d-src $S/c3-src`, build `$S/frozen/c3`. The rule: decision 0011 item 4, the sub-item "No text that the front end's
preprocessor evaluates otherwise than the compilers", (a) to (g), and 0074 item 18 (6)'s predicate names. The evidence: `$S/il-analyst-679-report-3.md` and `-4.md`; the implementer's
report `$S/edg-backend-683-report-1.md`. Jobs: (1) a wrong program of these classes that still passes (a use of the GNU comma accepted though the three differ: read the acceptance as positive
identification, and the text split behind it: comments, literals, nested parentheses, splices, a header's text, `#line`, two uses on a line, a use whose record's file differs from the
text read; the closure from `#if` lines and include lines: names it misses, `#elifdef`, a macro redefined between, one of a system header); (2) the order at the last gate: a finding collected and never
reported, a refusal displaced; (3) over-refusals an ordinary program meets (say how ordinary); (4) the record's and the page's text against the code. Say per finding: unsound or fail
closed; whether the base shares it. Verdict of its own.
Write part 1's verdict into your scratch report as soon as you have it and hand back BOTH at the end, unless part 1 blocks: then hand back at once.
