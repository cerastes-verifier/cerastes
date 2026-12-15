# Audit LL2 (M4.5f3 session 4): the re-read of the lint's fixes after Audit LL, 20 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write only under
`build/m4.5f3/s4/audit-ll2/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-5.md` (as well as handing it back). At most 1 verifier run (the lint's
own `java`). Time box: 20 minutes (30 at most); lead with the verdict.

**What to read:** Audit LL's report `build/m4.5f3/s4/auditor-report-4.md` (blocking 1: a lemma call at column 0 not read
by G5; should-fix 2: a temporary pointer argument not tied to its assignment; should-fix 3: `exhale` in a lemma's body;
note 5: an indented marker) and its probes `build/m4.5f3/s4/audit-ll/att*/`; the fix report
`build/m4.5f3/s4/lint-owner-2-report-2.md`; the frozen copy of the fixed lint `build/m4.5f3/s4/lint_viper.ll2.py` (= the
working tree's `scripts/lint_viper.py` at the time of this briefing) and its diff against the audited one, whose sha256
began `c45b56cfe055f301` (Audit LL's report gives it; `git diff` of the working tree against `3e70c9cc` shows the whole
Part L lint; compare with the auditor's description of the old code). **The question:** does each fix do what Audit LL
asked, and does any fix admit a shape the old rules refused or open a new way around G5 or L3 (a call spelled
otherwise: a line continuation, a call as the last line of a block, a call after a label, a `t__k` assigned in a
nested block above, an `exhale` spelled in another case or inside an `if`)? Run the lint (`python3
build/m4.5f3/s4/lint_viper.ll2.py <file>`, from the worktree root) on mutated copies of emitted files under
`build/m4.5f3/s4/l2b-full2/vpr/tests/**/lemma_*.vpr`. Classify blocking / should-fix / note; mark [R] or [I].
