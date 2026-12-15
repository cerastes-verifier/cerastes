# Audit MR (M4.5f3 session 4): the lint's Part M round (record 0074 items 19 and 20), 30 minutes, capped

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write only under
`build/m4.5f3/s4/audit-mr/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-7.md` (as well as handing it back). At most 2 verifier runs at a time
(you should need none: the lint is Python over files). Stop every process you start. Time box: 30 minutes, 40 at
most; lead with the verdict. **Cap:** only a finding where the lint ADMITS a wrong line (a map row or Viper text the
encoder's rule does not write) is blocking tonight; everything else is should-fix or a note for the next session.

**What changed** (`git diff 879d6f0f -- scripts/lint_viper.py scripts/lintcmp.py scripts/test_lint_viper.py
scripts/test_lintcmp.py`, in the session worktree; the lint is final, Commit 7's): `scripts/lint_viper.py` checks the
emitted Viper and its `.vpr.map` against the encoder's rules by positive identification (a line no rule identifies is
refused). Part M (record 0074 item 20; `internal/decisions/0074-ghost-sequences-and-ghost-code.md`) gives the
`decreases` line of a method and of a loop with an instance measure a second map row, id `predicateinstance.no.access`,
category `termination`, the text "at a recursive call the list or tree this measure counts is open, or is not the one
passed on, so the call cannot be shown to descend", at the same C position as the line's `termination.failed` row.
Until this round the lint refused that id everywhere ("unknown Viper error id"). The lint now admits it only on a line
that the method-head `decreases PL(p)` rule or `lint_list_loops`' list measure accepted (an out-set
`instance_measures`), through `instance_measure_rows_problem` (exactly one `termination.failed` row, at most one second
row, the same file/line/column, exactly the record's text, no note), and refuses the id by name on any line that is not
a check line. Also: the lint now refuses a line that already holds one of its own placeholders written literally
(`__C<k>`, `__D<k>`: Audit M's issue 2; `__U<k>`: the getter units'); `scripts/lintcmp.py` now loads each lint with its
own `run_tests` module.

**The question:** can the admission accept the id (or a second row) where the encoder would not write it: a getter
measure, an integer measure, `decreases _`, an empty `decreases`, a lemma's measure, a `decreases` line of a
`__wf`/`pf_` function, a measure over two instances, a row at another column or line, with another category or text, a
second row on a line whose first row is not `termination.failed`, two second rows, a row with a note? Can a line be
made to enter the out-set without the rule's full check (the out-set filled before the rule's own problems are known)?
Do the placeholder refusals miss a spelling the substitution would then misread? Is lintcmp's fix right (each side
sees its own `MAP_ERROR_IDS`)?

**What you read:** the diff above; the reports `build/m4.5f3/s4/lint-owner-m-report-1.md` and `-2.md`; the real
inputs: `build/m4.5f3/s4/m1/vpr/` (10,541 files of the frozen `m1` build, which writes the rows), the fixtures
`scripts/testdata/predicates/` and `scripts/testdata/part_m/`. Run the lint as
`python3 scripts/lint_viper.py <files or dir>` and the base lint as `git show 879d6f0f:scripts/lint_viper.py` saved
under your directory with `git show 879d6f0f:scripts/run_tests.py` beside it (the lint imports `run_tests`). Make
mutants of real files under your directory (never edit the tree).

Classify each finding blocking / should-fix / note; mark each claim [R] (read or run) or [I] (inferred); give each a
file you made.
