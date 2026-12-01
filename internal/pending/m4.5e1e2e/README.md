# What the fourth session of M4.5e1e2's continuation leaves beside the tree (2026-12-01)

The session kept its reports, briefings and logs in `.claude/worktrees/m4.5e1e2e/build/m4.5e1e2e/`, which goes
with the worktree. The third session's directory was lost that way (`internal/pending/m4.5e1e2d/README.md`),
so this session's is committed here. Nothing here is read by a tool; `internal/status.md` and
`internal/handoff.md` are the account, and these are its sources.

## `reports/`

- `orchestrator-state.md`: the orchestrator's log of the session: every step with its time (`date -u`),
  every agent, every test run inside and outside the plan's budget, every question with its answer, every
  deviation from the plan.
- `auditor-report-A1.md`, `-A2.md`, `-L3.md`, `-A3.md`, `-C4.md`, `-H5.md`: the six audit readings, each saved
  from the auditor's hand-back (the auditor cannot write files). A1: the lint step's first two items, the
  encoder's half of three dimensions, a local `T c[N][R][C]`. A2: a local array of structures with a matrix
  member, reads of a cell in loop invariants, cell types, the cube's lint rules. L3: the lint only (it
  found the hole in the type-keyed table). A3: a parameter that takes matrices (slice 2's lowering). C4:
  the closing short read of what changed after those. H5: the lint's last 30 changed lines.
- `il-analyst-report-1.md` to `-8.md` and `il-analyst-state.md`: the lowering of three dimensions, by five
  instances of the role. Report 1: the plan of sub-steps and the trusted allocation's text. 2 and 3: slice
  1 (automatic locals of both shapes; invariant reads; cell types). 4 and 5: slice 2 (a row parameter
  whose row is a matrix; ranges; loops; two places in one contract). **6 (corrected in 7): the table of the
  19 depth-3 forms `check.cpp` still refuses, with file, line, text and pinning case.** 8: the cases for a
  range over matrices against a range over rows. **The state file holds, in its last sections, the design
  notes for what is not begun** (a range over structures with a matrix member: "2i") and the facts each
  instance left for the next.
- `edg-backend-report-1.md` to `-13.md` and `edg-backend-state.md`: the box lanes and the baseline (1); the
  encoder's gated half re-read against the record, with the VIR shapes (2, 3); the end-to-end probes e2e1,
  e2e2 and e2e3 (4, 6, 10 Part C); the joined proofs j1, j2, j3 (5, 9, 11); the lint measured over the
  lowering's self-test output (7, 8, 10 Part A); **the depth-3 gate split by position** (10 Part B); the
  element-address text fix (12). 13: the final joined proof j6 and the preflight.
- `test-mutator-report-1.md` to `-13.md` and `test-mutator-state.md`: the lint step (1, 2, 6, 10, 12, 13)
  and the tests (3: question 395; 4, 5: the cube; 8, 9: the second shape; 11: the parameter and the pins).
  Seven instances of the role.
- `check-c9-summary.txt`: the summary lines of the one full check (Commit 9 `8bcf06d7`, on the box, 09:12:06 to
  10:26:05 UTC, green), with their line numbers in the full log (`check-e1e2e-c9.log` in
  `~/cerastes-s8/p-ubuntu-26.04` on the box; 1.4 MB, not committed).
- `handoff-draft-questions.md`, `status-entry.md`, `handoff-head.md`, `handoff-s3.md`, `handoff-q-final.md`:
  the closing documents as drafted during the session; `internal/status.md` and `internal/handoff.md` hold
  their final text.

## `briefings/`

Every briefing and task file as it was sent to an agent (`common.txt` is the first part of each).

## `audit-probes/`

`audit-<round>-probes.tgz`: the sources, scripts and `.out` files of each audit round's probes, copied from
the box (the kept Viper is not in them: it is in the lanes, `~/cerastes-e1e2/audit/build/audit-{A1,A2,L3,C4,H5}`
and `~/cerastes-e1e2/edg/build/audit-A3`, until those are cleaned). Extract with Python's `tarfile`: macOS
`tar` stopped early on one such archive in this session. Round H5's probes were not copied (its evidence
files are named in its report).

## `tools/`

Session scratch worth keeping, none with a self-test: the lint's set-difference and sharding scripts
(`shardlint.sh`, `lintcmp.sh`, `classify_gone.py`), the encoder owner's lint measurement over a lowering
snapshot (`lintmeas.sh`, `an.py`, `classify.py`), the lowering owners' sub-step runners (`il-run.sh`,
`il-cmp.sh`, `il-cmp2.sh`), two joined-proof runners (`j5proof.sh`, `j6runA.sh`), and the auditors' lint
mutation tools (`mutlint.py`, `variant_check.py`; `audit-L3/`: `ensfalse.py`, `regroup.py`, `mutalloc.py` and
the others round L3 used). They hold this session's paths and lane names. A plan that makes a mutation
battery over the trusted methods a standing proof of each lint rule should promote the ones it needs to
`scripts/` with a self-test (handoff §4, "What a worktree takes with it").
