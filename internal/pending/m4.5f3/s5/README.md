# M4.5f3 session 5 (2026-12-15): what the session kept

The details behind the status entry ("M4.5f3, session 5") and the handoff. Nothing here is read at session start
except where the handoff names a file.

- `state/orchestrator-state.md`: the orchestrator's log (every step with its UTC time, every agent and its report,
  every test run with its result, the owner's answer to question 1, the advisor's two readings, the deviations). The
  agents' state files beside it.
- `briefings/`: every briefing as given (`common.md` the rules for every agent; `edg-backend.md` the baseline and the
  anchor probe; `lint-owner.md` the lemma-call rows; `test-mutator-a.md` R10's tests; `test-mutator-d.md` Part D's 22
  (24) doc examples; `audit-r10.md`, `audit-lc.md`, `audit-d.md`).
- `reports/`: edg-backend 1 (the baseline `build/m4.5f3/s5/base`: 10,541 `.vpr`, 4,441 + 1,162 self-test cases, 3,889
  rejection runs, 7,539 walker listings), 2 (the probe: the attribute token's original position, the anchor's static
  assertion; the design of R10), 3 (R10 built, `frozen/a`, its five proofs); lint-owner 1 (rule G6, its survey of 187
  lemma calls, 24 mutants; set aside); test-mutator-a 1 and 2 (R10's 21 files, the four re-expected, the six retargeted
  `twin:` lines, 103 runs passed); test-mutator-d 1 and 2 (the 24 doc examples, 108 runs passed, the `cerastes verify`
  outputs the tutorial shows).
- `audits/`: the auditor's reports, all on Fable: 1 Audit R10 (sound, no finding), 2 Audit LC (G6: 0 blocking, 6
  should-fix; the reason G6 was set aside), 3 Audit D (the pages: no blocking, 5 should-fix taken, 7 notes).
- `lint-g6/`: G6 as built and not committed: `g6-scripts.patch` (against `fe215dc8`'s `scripts/lint_viper.py` and
  `scripts/test_lint_viper.py`), `testdata-lemma_rows/` (its two encoder fixtures and maps), `audit-lc-probes.tar.gz`
  (Audit LC's C sources, encoder outputs and the 58 hand-made `.vpr` probes): S9's input (`internal/notes/s9.md`).
- `probes.tar.gz`: probe sources and outputs: the edg-backend's R10 probes (`edg-backend/p/`), Audit R10's
  (`audit-r10/`) and Audit D's (`audit-d/`).
- `mutation/`: the mutation lane on the session's 12 new must-fail files (`run.log`, `owed.md`: 69 mutants, 0 new
  unkilled row groups; `results.jsonl` left out).
