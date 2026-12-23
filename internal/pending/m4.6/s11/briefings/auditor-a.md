# auditor-a (M4.6 session 11): question 679, text read in two ways is refused; one full round, 75 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11`).
You cannot write files in the repository: write your report to a scratch file you can create and hand back its path, the
verdict (PASS / PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. Never call the advisor. Machine share: 2 processes; frozen
binaries with the regeneration hook `--cerastes_verify_selftest=silicon_timeout` ("Silicon did not finish within 0 seconds" = every
gate let the program through), at most 3 full `cerastes verify` runs; no `run_tests.py`. Two other sessions' java/z3 run here: leave them.

**The item.** Decision 0074 item 18's two session 11 paragraphs ("Shapes read otherwise than the compilers read them", "The rule for
them") and decision 0011 item 4's changed sentence. The code: `src/backend/pp_scan.{h,cpp}`, `src/backend/annotation_checks.cpp`,
`src/backend/diagnostics.def`, `src/driver/selftest.cpp`. The implementer's report `$S/edg-backend-679-report-1.md`; the generated comparison
`$S/il-analyst-679-report-*.md` (its model, oracle and generator under `$S/il-analyst-679/`: the front end's reading is its compile mode, not its
`-E`); the advisor's report `$S/advisor-report-1.md`; session 10's Audits A3 and A4 (`internal/pending/m4.6/s10/audits/`).

**Jobs, in order** ([R] program and outcome on the frozen build, or [I]):
1. **A wrong program that still verifies** because EDG, gcc 16 or clang 21 reads a verified file's text differently, in `--std=c23` or
   `--std=c++20`: a shape no reading of the table covers, a combination of two shapes, a shape in a user header, in a command-line
   body, in a macro's text. Read the lexers' sources where you can (`third_party/edg/src/lexical.c`, `preproc.c`), not only the shapes in the reports.
2. **The code against the record:** each cell of the table, each of (1) to (5); the comparison per newline (state equality with the raw
   delimiter; end of file; a file without a last newline; splices inside `*/`, inside a directive name, inside a prefix); the early returns
   that skip the new check (an unreadable file, another refusal first): is a file ever accepted while a rule applies?
3. **Regressions:** a program refused by the base (`$S/frozen/base/`) that the new build accepts; an existing program newly refused (the
   differential `$S/edg-backend-base-report-2.md` when it exists).
4. **B2 (rule (5)):** a listed name, `__COUNTER__` or a piece of one that still hides beside a byte from 0x80, in all three places the reader reports
   runs (identifiers, numbers, raw strings and character literals).
5. The records' and the page's new text (`doc/modules/ROOT/pages/verifying.adoc`, "Text that compilers read differently"): a sentence the code does not
   make true.
Per finding say whether it is unsound or fail closed, and whether the base shares it. State what you did not check.

**The snapshot:** `5947e44fdc1ce6f9cd67539edc35afad98860f49` (refs/tmp/m4.6-s11-snapA), checked out in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/audit-a` (its `build/` holds the frozen c1 binaries, sha256 as `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/frozen/c1/`); the
diff: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 diff c220ed2e 5947e44fdc1ce6f9cd67539edc35afad98860f49`. The rule changed after the advisor's report: read the record in the snapshot, parts (1) to (6); the
advisor's findings 1 to 5 are in it. The implementer's report may arrive while you work (`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/edg-backend-679-report-1.md`); a generated comparison of the three
compilers against this very build runs beside you (`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/il-analyst-679b-report-*.md`): do not repeat it, use your time on what a generator does not reach.
Decision 0011's sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (question 683) is NOT built yet: a later commit
with its own audit; out of scope here except where the two rules meet.
