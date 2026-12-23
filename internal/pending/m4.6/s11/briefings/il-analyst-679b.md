# il-analyst-679b (M4.6 session 11): phase 2, the frozen build against the model and the three preprocessors

You take over from il-analyst-679 (context full). Read `$S/briefings/common.md`, `$S/briefings/il-analyst-679.md` (its phase 2), its state file
`$S/il-analyst-679-state.md` and reports `$S/il-analyst-679-report-{1,2,3,4}.md`, and the rule as it now stands: decision 0074 item 18, "The rule for
them", (1) to (6) (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`). Role `il-analyst-679b`, reports `$S/il-analyst-679b-report-<k>.md`, state
`$S/il-analyst-679b-state.md`, files under `$S/il-analyst-679b/` (copy model.py, oracle.py, gen2.py there and edit the copies). You edit nothing in the
repository. Machine share: 3 processes (preprocessors, compilers to `-S`, the no-Silicon hook). Never call the advisor; never commit.
The build: `$S/frozen/c1/` (README, SHA256SUMS). What changed since the model: (2) the floor, (4)(b) after a number, (4)(d), (5) `#` after the end of a
multi-line comment, (6)'s `%` clause, gcc's character literals on include lines, the character table in `src/backend/pp_scan.cpp`.
1. **The oracle against the build** (this is the test that counts, no model in between): every divergent file you have (all seeds, probes, matrices), plus a
   new generated set (your generator with the new shapes' pieces added: comments over lines before `#`, `'e+`, `%` `:` pastes, `<a\>b>`, multi-line comments on
   directive lines; new seeds, at least 3,000 per language that EDG and a native accept): EDG's compile mode and gcc-16/clang-21 differ => c1 must refuse
   (any diagnostic). A divergent file that c1 lets through ("Silicon did not finish within 0 seconds") is a hole: report it at once, minimized.
2. The over-refusals: files that all three read alike and c1 refuses with `ambiguous_source_text`: count them by clause and name the commonest ordinary shape,
   if there is any (the floor and `1'000 /*` are known).
3. If time is left: the model updated to the new record, and its verdict against c1's on every file (a difference is a bug in one of them).
Time box 60 minutes. Hand back with the counts, or at once with a hole.
