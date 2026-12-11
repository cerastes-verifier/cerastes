# Audit B2 (M4.5f3 session 2): Part B's fixes (scoped re-read) and the lint's Part B rules (full read), 90 minutes

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has. Never call the `advisor` tool. Write nothing but your probes, under `build/m4.5f3/s2/audit-b2/` of the session
worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3` (create it), and your report
`build/m4.5f3/s2/auditor-report-3.md` (as well as handing it back). Machine share: at most 4 concurrent verifier runs,
batches through `xargs -P` only, none while a `run_tests.py` or `viper_mutate.py` run is active (`ps -eo args | awk
'$1 ~ /python/ && /run_tests.py|viper_mutate.py/'`). No-Silicon probes through the regeneration hook
(`--cerastes_verify_selftest=silicon_timeout`). Stop every process you start before you hand back.

**What you read.** The snapshot `B3` = `4f142ba57c13c80f91f139bd11257f8f146225a5` (`refs/tmp/f3-b3`) against `B` = `4d9b1be7` (`refs/tmp/f3-b1`,
audited in Audit B: `build/m4.5f3/s2/auditor-report-1.md` with its addendum, which you read first) and the base
`7deedf9e`. The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` is detached
at `B3` with the frozen binaries of `b3` in its `build/` (`. build/env.sh` there; a frozen `cerastes` reads the session
worktree's `include/cerastes.h`). The rule text: record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`)
items 3, 8, 10 and 19 as amended this session.

**Part 1, the scoped re-read (about 30 minutes): the diff of `src/` from `B` to `B3`** (`git diff 4d9b1be7 4f142ba57c13c80f91f139bd11257f8f146225a5
-- src`), which holds: (A) item 10's back-edge leak rows counted for the pair (`perm(P(x)) <= ((a == b) ? (2 * write) :
write)`; the il-analyst's `build/m4.5f3/s2/il-analyst-report-3.md`); (C) the counted pair as ONE assertion with one
text (`il-analyst-report-4.md`; your addendum 1 measured the form); the self-test case fixes; and the reader's
narrowing of a value clause (`edg-backend-report-3.md`: a getter on the link against another or `_empty` only; `_of`,
`_concat`, `?:` refused with `sequence`; a clause length must apply a getter). Is each fix sound and no weaker than
what it replaced; does any row outside the counted pair change; does the one text read true in every failing state;
is the third-null leak twin (`tests/memory/negative/pred_seq_pair_third_null_carried.c`) a real must-fail? The runs on
`b3`: `build/m4.5f3/s2/test-mutator-report-9.md` (when written) and `build/m4.5f3/s2/test-mutator/run3.out`.

**Part 2, the lint's Part B rules, a full read (about 60 minutes)** (record 0067; record 0074 item 19; your report 1's
attack 6 saw a lint that refused all real output, so this is the first read of the rules in their final form): the diff
of `scripts/lint_viper.py` and its tests from `B` (and from the base) to `B3`, the lint-owner's reports
`build/m4.5f3/s2/lint-owner-report-*.md`. Each new admission must be positive identification of exactly the shape the
encoder writes (the real emitted files: `build/m4.5f3/s2/b3/vpr/` when written, else the regeneration you make with the
hook): write hand-made Viper that passes a new rule while holding a bracket, an operator, a `Seq` use, a row shape or
a value the encoder never writes; check that no old refusal was weakened (the base lint is the oracle on the base's
Viper: `build/m4.5f3/s2/base/vpr/`); the combined item-10 row: both conjuncts pinned (your M5 tautology, `&&` to `||`,
the first conjunct dropped, `(a == null)` to `(b == null)`), the old separate counted row refused; the getter's value,
the value clause, a guarded application as an argument, the `__wf` framing row (your report 1's issue 4 (a) to (d)).

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the command)
or [I] (inferred), and say which claims you reproduced and which you could not.

**Timing (added at spawn, 03:50 UTC).** Part 1 now: `src/` at `B3` is final (`cerastes` c4c6acb656cd,
`cerastes-vir-selftest` bf4b70ee9c47, both in the audit worktree's `build/`; the regeneration `build/m4.5f3/s2/b3/vpr/`
and the self-test outputs `build/m4.5f3/s2/b3/selftest2/` exist). The runs since your report 1: `b3` Part B
242 + 1 (`test-mutator-report-9.md`; the one a self-test case's stale second `expect`, fixed: `b3/selftest2`), Part P 40
passed (`test-mutator-p-report-2.md`), the mutation lane (`test-mutator-report-10.md`, with two new leak twins).
**Part 2 waits for the lint's final form:** the lint-owner is running its gate now; I will message you a second
snapshot (`refs/tmp/f3-b3l`) when the lint is final. Read Part 1 first; if the message has not come when Part 1 is
done, read the lint diff in the session worktree as it stands and say so.
