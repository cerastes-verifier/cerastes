# M4.5f3 session 3 (2026-12-11): what the session kept

The details behind the status entry ("M4.5f3, session 3") and the handoff. Nothing here is read at session start
except where the handoff names a file.

- `state/orchestrator-state.md`: the orchestrator's log (every step with its UTC time, every agent and its report,
  every test run with its result, the questions Q-s3-1 to Q-s3-8 and Q-s1-1, the deviations D1 to D12). The agents'
  state files beside it.
- `briefings/`: every briefing as given (`common.md` the rules for every agent; `audit-*.md` the eleven audit briefings;
  `part-m.md` Part M's briefing, written for session 4).
- `reports/`: every agent's report: edg-backend 1 and 2 (the baseline, Part E), edg-backend-g 1 and 2 (Part G's
  reader, the sweeps, the proofs on `g1`), edg-backend-p 1 and 2, -p3 1 and 2, -p5 1 and 2 (the preprocessor channel,
  rounds 1 to 6), il-analyst 1 and 2 with `il-analyst-g-vir-form.md` (Part G's VIR form and lowering), lint-owner 1 to
  4, test-mutator 1 to 3 (Part E's pins, Part G's drafts), test-mutator-g 1 to 8 (the runs and the mutation lane; every
  correction under question 160 with its reason), test-mutator-g6 1 and 2 (the last runs, on `g6` and `g7`).
- `audits/`: the auditor's reports (every round on Opus by the owner's choice, Q-s3-1): 1 Audit E (Part E), 2 Audit G
  (Part G: the preprocessor channel found), 3 Audit GL (Part G's lint), 4 Audit G2, 5 Audit GL2, 6 Audit G3, 7 Audit
  G4, 8 Audit G5, 9 Audit G6 (the preprocessor rule's five re-reads), 10 Audit G7 (the re-read, after Commit 5, of the three changes
  it took after their last audit: the sixth round, the lint's GL2 fix, the harness's `-D`).
- `probes.tar.gz`: the auditors' and implementers' probe programs and scripts (sources only, 1,011 files), among them
  Part E's `edg-backend/p/a.c`, `b.cpp`, `c2.cpp` (`internal/il-inventory.md` cites them) and every audit probe of the
  preprocessor channel (`audit-g/m0*`, `audit-g2/d0*`, `audit-g3/p0*`, `audit-g4/q0*`, `audit-g5/s02*`, `e0*`,
  `audit-g6/x01*`, `t0*`).
- `tools/`: `cmpwalk.py` (walker listing and diagnostics of every test file, base against a build), `mv_g.sh` (the
  Part G drafts' mover), `pp/` (the preprocessor rule's attack script, 135 cases; its fuzzers against the stock front
  end's `-E`; `fe_diff*.py`, the front-end-only and walk-mode sweep). `attack.py` holds its 135 cases inline and writes
  its corpus itself into `D`; to run it from here, set its `ROOT` (the worktree) and `D` (a scratch directory) at lines 4
  and 5, and point its binaries at a build of the commit under test.
