# Audit ML (M4.6 session 7): Part M's lint rules (record 0075 items 17 and 18), one full round, 45 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool or spawn the advisor agent.** Time box: 45
minutes from your start (`date -u`). **Machine share: 2** (`CERASTES_JOBS=1` for every lint run; Silicon only to show a
hand-written escape verifies, under `setsid -w timeout 300`; never `scripts/run_tests.py`). Write your report to a
scratch file and hand back its path, the verdict (PASS, or BLOCKING with the list) and the blocking list.

**Why it matters.** Part M makes `main(int argc, char **argv)` the entry (record 0075 item 17 and its paragraph
"Amended before Part M's code", `internal/decisions/0075-chars-and-strings.md`). Its soundness rests on facts only the
lint can pin in the emitted Viper: `ARGV_LIVE` (an uninterpreted function, `domain Block`) has no axiom and no body;
the only row stating it is `program_start`'s last argument row; `program_start` is called once, by the entry, with the
entry's own formals (a second call would hold `write` on `argv`'s cells; other actuals would state the rows of another
array); the disjunct `|| ARGV_LIVE(block_of(t))` appears only in the use rows of the entry's body, only in a program
with this entry; the entry's amount `amt_0` is assigned once, `write / 2`. The tip's lint accepts every escape of these
(lint-owner-m's design report). Audit M0 (`build/m4.6/s7/auditor-m0-report.md`, should-fix 7) asked that the one-call
rule be treated as a soundness pin with ablation twins.

**Materials** (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7`): the rules in a
private copy: `$S/lint-owner-m2/tree2/scripts/` (the worktree's scripts as of about 05:35Z with Part M's diff applied;
the diff alone is `$S/lint-owner-m2/part-m.diff`); the implementer's report `$S/lint-owner-m2-report-1.md` (each rule,
what it accepts, the twins, the ablation table); the design `$S/design-m-lint.md`; the encoder's real Part M Viper:
`$S/lint-owner-m2/vpr/` (the `main_args_*` tests on the final Part M build `$S/frozen/m3/`) and
`$S/il-analyst-m2/st/ma_*.vpr` (the VIR self-test's Part M cases). Run the lint from the private copy:
`cd $S/lint-owner-m2/tree2 && CERASTES_JOBS=1 python3 scripts/lint_viper.py <files>` (check the report for how it was
run there).

**Questions:** hand-write Viper from a real Part M file and try to pass the rules with: `ARGV_LIVE` stated in another
method's `ensures` or `requires`, in an axiom of any domain, in a function body, in a loop invariant, in a predicate;
a second `ARGV_LIVE` declaration or another function in `domain Block`; the disjunct in a program without the entry,
in a non-entry method, in another row; a second `program_start` call, a call moved, other actuals; `amt_0` assigned
twice or another amount; a row of `program_start` changed, dropped, moved or regrouped (`write / 2` to `write`, `argc`
to `argc + 1`, the null row, the well-formedness row's `<=` to `<`); a trailing statement after a disjunct row on the
same line; text crafted to unbalance a compound `X` in the disjunct. Each accepted escape that Silicon then verifies is
blocking. Also: do the deviations of the report (the corpus directory `part_m_args/`, the relaxed closed list of
`domain Block`'s functions, the `amt_0` exemptions in `lint_perm_locals`, `lint_quantified_rows`, `lint_wf_formals`)
open anything?
Report: the verdict, each blocking item with its Viper and runs, should-fix items, notes, what you did not get to.
