# What M4.5e1e2's Part W session leaves beside the tree (2026-12-01/02)

The session kept its reports, briefings and logs in `.claude/worktrees/m4.5e1e2f/build/m4.5e1e2f/`, which goes with
the worktree, so they are committed here (the plan's section 2). Nothing here is read by a tool; `internal/status.md`
and `internal/handoff.md` are the account, and these are its sources. Files over 300 KB (the audits' measurement
tables, a bundle, kept copies of source files that the snapshot refs reproduce) were left out, and so were every
position map (`.map`) and the Viper each probe's run emitted into an `out/` directory: the probe's C source and the
snapshot's binaries regenerate them. The audit rounds' full directories stay in the box lane `~/cerastes-e1e2/audit`
(`build/audit-LW*/`) until the owner removes them.

## `reports/`

- `orchestrator-state.md`: the orchestrator's log of the session: every step with its time (`date -u`), every agent,
  every run inside and outside the plan's budget, every question with its answer, every deviation from the plan.
- `auditor-report-LW.md`, `-LW2.md`, `-LW3.md`: the three readings of audit round LW, each saved from the auditor's
  report (LW: the joined tree j2 with the bound-local delta and question 429's re-pointing; LW2: the delta j2 → j3,
  the first fix of question 433 and the ablation; LW3: the delta j3 → j4, the combine without its loaded-type clause).
- `il-analyst-report-1.md` and `il-analyst-state.md`: the lowering of the witness (sub-steps W1 to W3, the cases
  `e1e2w_*`) and question 429's `check.cpp` table; its reports 2 to 4 came back as hand-backs only, and the state
  log holds them (17:03, 17:05 and 17:55 UTC).
- `edg-backend-report-1.md` to `-12.md` and `edg-backend-state.md`: Step 0 (the box lanes, `box_lane.sh`'s job
  counts, the baseline); question 429's `encode.cpp` table and its proofs (2, 10); the joined proofs on j1 and j2
  (4, 7); the 26 hand-edited fixtures regenerated (5); `internal/encoding.md` and the developer guide (3, 6, 9, 12);
  the shapes A and B written for audit LW (8); the preflight's share (11).
- `lint-owner-report-1.md` to `-8.md` and `lint-owner-state.md`: the lint's witness rules, `lint_mutate.py` and
  `lintcmp.py` (1, 2), the bound local of question 436 (3), the phase B proofs on each lint snapshot (4, 6, 8), the
  fixes after audit LW (5) and after LW2 (7). Four instances of the role. **Corrected by audit round LW3 (finding
  1):** report 7's "no real twin is decided by the entry-pinned run" and "the scripted-runs test is the only killer
  of 'any run clears'" are false: a partial restatement is refused by the pinned run alone, and the real-text
  `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` pins it (record
  0064 item 17 has it right). Report 5's "no shape remains that the base accepts and (a) refuses" is withdrawn by
  report 7.
- `test-mutator-report-1.md` to `-5.md` and `test-mutator-state.md`: the six tests (1, 3), R3 at Step 0 (2), the
  withdrawn twin and its replacement (4, question 435), the preflight's share (5).
- `repoint-table.md`: question 429's table of every literal that named M4.5e2, its theme in `plan.md`'s table, its
  home, and whether it was re-pointed.
- `commit1-msg.txt`, `commit2-msg.txt`, `status-draft.md`, `handoff-head-draft.md`, `handoff-q-draft.md`: the
  closing documents as drafted; `internal/status.md`, `internal/handoff.md` and the commits hold their final text.
- `box-quota.log`: each switch between the box's capped table and its window table.
- `check-summary.txt`: the summary lines of the one full check, with their line numbers in the full log
  (`check-e1e2f-w-j4q.log` in `~/cerastes-s8/p-ubuntu-26.04` on the box, not committed).

## `briefings/`

Each agent's briefing as sent, brackets filled.

## `tools/`

- `compose.sh`: composes a joined tree from snapshot refs on the session's base with a temporary index (refuses a
  path two refs change); every snapshot `refs/tmp/e1e2f-j*` was made with it.
- `fullcheck.sh`: ships a ref as a bundle into the check lane, builds it, and starts the full check detached.
- `stage-pending.sh`: builds this directory.
- `mk_repoint_table.py`, `apply_repoint.py`, `prove_repoint.py`: question 429's classification, edit and proof.
- `stripcmp.py`: the comparison of Flips W (every changed `.vpr` equal to the baseline once the witness comment is
  stripped; every `.map` identical).
- `il-cmp.sh`, `il-run.sh`, `pf.sh`, `box_lane.il.sh`, `e2_funcs.txt`: the il-analyst's and edg-backend's helpers.

## `audit-probes/`

The three audit readings' probe programs, their Viper and their scripts (`LW/`, `LW2/`, `LW3/`), and `lw-shapes/`
(edg-backend's shapes A and B, written for audit LW). The ones the lint's self-test pins are also fixtures under
`scripts/testdata/part_w/`.

## `withdrawn/`

`lint_two_types_atoms_call.c`: the error twin that ran past 120 s in c23 and was withdrawn undecided, not edited
(question 435).

## `runs/`

The lint-owner's scratch scripts and logs (`lint-owner/`), and small run outputs of the other agents (`t5/`, `w3/`,
`pre/`).
