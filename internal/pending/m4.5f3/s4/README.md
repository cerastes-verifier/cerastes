# M4.5f3 session 4 (2026-12-14): what the session kept

The details behind the status entry ("M4.5f3, session 4") and the handoff. Nothing here is read at session start
except where the handoff names a file.

- `state/orchestrator-state.md`: the orchestrator's log (every step with its UTC time, every agent and its report,
  every test run with its result, the questions Q-s4-1 to Q-s4-3, the advisor's answers, the deviations D1 to D11). The
  agents' state files beside it.
- `briefings/`: every briefing as given (`common.md` the rules for every agent; `audit-*.md` the seven audit briefings;
  `lint-owner-m2.md` the round after Audit MR; `fix-l2.md` the round after Audit L; `part-m.md` Part M's, written in
  session 3).
- `l-reader.md` (edg-backend-l: the IL of a lemma, its call and its contract; the reader's design, with the probes it
  cites) and `l-vir-form.md` (il-analyst: the lemma's VIR form and lowering; the four decisions the advisor settled,
  record 0074 item 16 "Settled before Part L's code").
- `reports/`: every agent's report: edg-backend-r7 1 and 2 (round 7: the baseline on `frozen/base`, the rule and its
  proofs), test-mutator-r7 1 and 2 (round 7's pins and re-expected tests), il-analyst 1 and 2 (the GCC 15 fix, the VIR
  design), il-analyst-l2 1 and 2 (the lowering, `instance_call_rules`), edg-backend-l 1 (the IL probes), -l2, -l3, -l4
  (the reader, the reverse sweep, the anchor, Audit L's and L2's fixes; the builds `l1`, `l2`, `l2b`), test-mutator-l,
  -l2, -l3 (the drafts, the runs, every question-160 correction with its reason, the cell-argument tests),
  test-mutator-mut 1 and 2 (the mutation lane: 334 mutants in run 1, ten tests added, the owed rows), lint-owner 1,
  lint-owner-2 1 to 3 (the lint's lemma rules G5 and L3, Audit LL's and LL2's fixes, the residue rule), edg-backend-m
  1 to 3, il-analyst-m 1 and 2, test-mutator-m 1 to 3 (Part M: the row, the driver, F2's proofs on `m1`, the
  reproducer), lint-owner-m 1 and 2 (Part M's lint: `KIND_IDS`, F2's committed maps, the placeholders, `lintcmp.py`),
  lint-owner-m2 1 (rule L5 after Audit MR; its Task 3: the row above a lemma call is not compared with the callee's
  `requires`), test-mutator-fix 1 (the full check's one failure, `seq_macro_define_lemma.c`).
- `audits/`: the auditor's reports, all on Fable: 1 Audit G8 (round 7: clean), 2 Audit L (Part L: the prefix before
  `CERASTES_LEMMA`, a wrong program verified in the uncommitted tree; three should-fix), 3 Audit L2 (the fix round: the
  anchorless spellings measured; an attribute-declaration the IL does not keep), 4 Audit LL and 5 Audit LL2 (the lint's
  lemma rules), 6 Audit M (Part M and the lint's last Part L round), 7 Audit MR (Commit 7's lint,
  capped: a lemma holding a node predicate admitted; fixed by L5).
- `probes/`: the orchestrator's probes: `r7/` (round 7's approach: which re-splits need a paste; the quote forms),
  `anchor/` (the anchor's native behaviour per prefix, C and C++), `cellarg/` (the cell read in a lemma-call argument),
  `audit-g6/`, `audit-g7/` (session 3's routes re-run on the base).
- `probes.tar.gz`: the auditors' and implementers' probe programs and scripts (sources only, 1,427 files, and Audit MR's
  witness `audit-mr/issue1_*`; session 3's audit probes, which round 7's agents copied, and generated corpora are left
  out): `edg-backend-l/probes/` (the reader's, `pr/s01*` and `pr/u01*` cited by `internal/notes/m5.md`), `audit-l/p/`,
  `audit-l2/p/`, `audit-ll*/` (the lint attacks and their generators), `test-mutator-*/drafts*/` (the drafts as first
  written).
- `tools/pp/`: round 7's copy of the preprocessor rule's attack script (`attack.py`, 185 cases inline; set its `ROOT`
  and `D` before running), its fuzzers (`fuzz/`, with the new families `lq_*`, `fq_*`, `ex_*`), `fe_diff7.py` (the
  front-end-only sweep), `probe_sweep.py`, `scan_hazards.cpp` (a stand-alone driver of the scan), `cmpwalk.py`.
