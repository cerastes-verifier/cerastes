# Audit G (M4.6 session 7): the lint's grouping hole (question 654), one full round, 45 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool or spawn the advisor agent.** Time box: 45
minutes from your start (`date -u`). **Machine share: 2** (`CERASTES_JOBS=1` for every lint run: its token stage is a
JVM; never `scripts/run_tests.py`). Write your report to a scratch file and hand back its path, the verdict (PASS, or
BLOCKING with the list) and the blocking list.

**Why it matters.** The lint (record 0067, `scripts/lint_viper.py`) is the only independent check of the rows the
encoder writes under a trusted contract (assumptions): if the encoder ever wrote a wrong trusted row, the lint is what
refuses the program. Many rules compared a trusted row with the expected text through `norm_viper`, which drops
grouping parentheses, so a row whose parentheses moved (`forall k, j :: (A && B) ==> R` as `A && (B ==> R)`: as an
`ensures`, `A` of every `k`, false, so everything after verifies) was accepted. The owner's answer 654
(`internal/questions.md`) asked to close it. The change: `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
diff 506c145d refs/tmp/m4.6-s7-g` (4 files). Audit worktree (a detached checkout of the snapshot):
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7/audit-g-wt`; the tip's lint is
`build/m4.6/s7/base-wt/scripts/` (the oracle). The implementer's report: `build/m4.6/s7/lint-owner-g-report-1.md` (and
its logs under `build/m4.6/s7/lint-owner-g/`); the earlier survey: `internal/pending/m4.6/s6/h/lint-owner-h2-report-1.md`
section 5. Real encoder output to try: `build/m4.6/s7/base/st/*.vpr` (the VIR self-test) and `build/m4.6/s7/base/vpr/`
(every test's Viper), both at the tip.

**Questions:**
1. **Never looser.** The change replaced 35 `norm_viper(X) ==/!= norm_viper(Y)` comparisons with `same_viper` over a
   new expression reader (`canon_viper`), added `lint_grouping_forms`, and changed expected texts. Find a Viper text the
   tip's lint refuses and this one accepts (a regrouped or otherwise altered trusted row, a text the reader misparses as
   equal, an unreadable text). The implementer claims equal canonical form implies equal `norm_viper`: check the claim
   in the reader's code, and check that an unreadable text is never "the same" as anything (no fallback to
   `norm_viper` or to the raw text).
2. **Closed.** The three families of the survey (`alloc_struct` two-binder rows, `copy_arr_<t>`, the one-cell views'
   first clause) and the fourth (array leaves' range row): a regrouped row of each is refused. Hand-write a few
   regroupings the mutation classes may not generate (`||` regrouped, a `?:`, a negation moved).
3. **The guard's written-text alternatives** (the report's site for the regex reverted at about 05:58Z): can they accept
   a row the encoder does not write?
4. **Not over-strict on real output:** does the change refuse any file of `base/st` or `base/vpr` (sample them; another
   agent runs the whole corpora)?
Report: the verdict, each blocking item with the text and the command that shows it, should-fix items, notes, what you
did not get to.
