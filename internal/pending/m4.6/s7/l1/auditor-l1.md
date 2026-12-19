# Audit L1 (M4.6 session 7): question 657's fix, a held group beside a loop's place, one full round, 45 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool or spawn the advisor agent.** Time box: 45
minutes from your start (`date -u`). **Machine share: 3** (direct `cerastes verify` or Silicon under `setsid -w timeout
300`; never `scripts/run_tests.py`; stop every process you start). Write your report to a scratch file and hand back
its path, the verdict (PASS, or BLOCKING with the list) and the blocking list.

**The change.** A loop that carries a held group (a string literal's or a read-only `const` global's) and a place of a
parameter or of the entry's `argv` ended in an internal check: decision 0038 item 3's automatic invariant re-asserts
the place's liveness cell at the snapshot `kl = perm(lvloc(block_of(p)).lv)` taken before the loop, while the group's
invariant asks for its own share of its block's liveness; in a model where the blocks are one (two literals may share
storage), `kl` counts the group's share twice. The fix subtracts it: `kl := perm(...) - ((lvloc(block_of(p)) ==
lvloc(G)) ? S : none)` per carried group (B), and the same for the value and flag snapshots of a parameter's cell place
over the field of a carried group's cells (B-V). Record 0075 item 9's paragraph "Amended in session 7 (question 657
...)" (`internal/decisions/0075-chars-and-strings.md`) states the rule and its soundness argument; read it first.

**Materials** (W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, S = `$W/build/m4.6/s7`): the
diff `git -C $W diff refs/tmp/m4.6-s7-m3 refs/tmp/m4.6-s7-l1` (`src/vir/lower.cpp`, the self-test cases
`src/viper/selftest_cases72.inc`, the record); the audit worktree `$S/audit-m-wt` (a detached checkout of
`refs/tmp/m4.6-s7-l1`; its `build/env.sh` points at the frozen binaries `$S/frozen/l1/`; the previous build is
`$S/frozen/m3/`); the design and the implementer's report `$S/design-l1.md`, `$S/il-analyst-l1-report-2.md`, with its
probes under `$S/il-analyst-l1/` (`p/`, `n/`, `v/`, `e/`).

**Questions** (a finding is a concrete program with the run that shows it):
1. Can the subtraction let a loop end, or a later row pass, holding more than was held before the loop (a permission
   created), in any model? A loop body that consumes part of the place, frees, writes, lends to a callee, or changes
   which block the place's pointer names; a group carried by the loop but not held, or held and not carried.
2. Is the scope exactly what the record says (parameter and entry places; cell places only over the group's field):
   can the subtracted form be printed for a local, heap or global place, or when the group rows are not in the loop's
   invariants (the "carries the groups" decision was moved before the snapshots)?
3. Can the term's amount be wrong (another group's share, a group listed twice, the order), and is a negative amount
   always ill-formed (fail closed), never silently clamped?
4. Byte-identity: does any program that did not end in the internal error change (the implementer's regeneration says
   none in the suite; probe the shapes near the guard)?
5. The listed limit (a wrong program's store through a same-field `reads` place also prints an internal check): fail
   closed in every case, never a verification?
Report: the verdict, each blocking item with its program and runs, should-fix items, notes, what you did not get to.
