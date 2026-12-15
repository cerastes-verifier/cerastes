# Audit M (M4.5f3 session 4): Part M (record 0074 item 20) and the lint's last Part L round, 30 to 45 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write only under
`build/m4.5f3/s4/audit-m/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-6.md` (as well as handing it back). At most 2 verifier runs at a time.
Stop every process you start. Time box: 30 minutes, 45 at most; lead with the verdict.

**Part M** (record 0074 item 20; `internal/decisions/0074-ghost-sequences-and-ghost-code.md`; question 570 and the
owner's answer Q-s1-1): Silicon reports "Accessing predicate instance might fail" (id `predicateinstance.no.access`,
reason `insufficient.permission`) at a method's `decreases` line when, at a recursive call, the instance the measure
counts is open or is not the one passed on; until now the driver had no map row for it and the run ended in exit 3
("not a known kind": fail closed). Part M gives the `decreases` line of a method and of a loop with an instance measure a
second map row with that id, category `termination`, text "at a recursive call the list or tree this measure counts is
open, or is not the one passed on, so the call cannot be shown to descend"; the driver accepts that id only with that
reason and only on a row of that id; the `.vpr` text does not change. **The question:** can the new row or the driver's
acceptance turn a run that should fail (or end in exit 3) into a verification, or map an error to the wrong place: the
id accepted with another reason, on a line without an instance measure, from an error at another line; the row present
where no instance measure stands (a getter, an integer measure, a lemma); two errors at one line merged into one; the
harness tables and the driver disagreeing.

**What you read:** in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
(detached at `refs/tmp/f3-s4-snap-m1`, its `build/` holding `build/m4.5f3/s4/frozen/m1/`): `git diff 879d6f0f refs/tmp/f3-s4-snap-m1 -- src scripts
tests`; the reports `build/m4.5f3/s4/edg-backend-m-report-1.md` to `-3.md` (the driver, the build, the proofs),
`il-analyst-m-report-2.md` (the VIR row; its deviations: the self-test case `listpc_never_opens` now counts two rows at
its line; a lemma with an instance measure is unreachable, so it has no case), `test-mutator-m-report-1.md` (the
tests; the method-form `.vpr` pin is shaped differently from the planning's reproducer: read why), and
`lint-owner-m-report-1.md` (the lint's `KIND_IDS`). The reproducer `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c`.

**Also read (the lint's last Part L round, committed in `879d6f0f` without its own re-read):** the diff between
`build/m4.5f3/s4/lint_viper.ll2.py` (the lint Audit LL2 read) and `git show 879d6f0f:scripts/lint_viper.py`: three
narrowings after Audit LL2 (no call statement in a `__wf` method's body; no `label`/`goto` between a lemma call's
temporary and the call; a lemma call dispatched to G5 whatever its target), one admission (a pointer's own cell
`v_<p>.v_<t>` as a lemma call's argument, with its null, held and initialization rows; probes
`build/m4.5f3/s4/probes/cellarg/`) and a residue rule (every occurrence of a lemma method's name outside its head must
stand on a line G5 accepted); the report `build/m4.5f3/s4/lint-owner-2-report-3.md`. Does the admission accept a cell
read without its three rows, a cell of another variable, or a read outside a lemma call's argument? Can the residue
rule be passed by a name the encoder never writes?

Classify each finding blocking / should-fix / note; mark each claim [R] or [I]; give each a program or a file.
