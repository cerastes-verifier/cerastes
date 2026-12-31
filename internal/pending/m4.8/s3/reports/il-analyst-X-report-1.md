# il-analyst-X report 1: the three expectations are corrected; all of steps 1-7 pass. Not committed.

Changed in W (git status: these three only, plus the untracked AGENTS.md and .codex/):
- src/viper/selftest_cases123.inc: siteread_range and siteread_owner freed, fail_only index 0U -> 1U; siteread_order `after`,
  k.fail(... 2U, "", ...) -> k.fail_only("permission", where, 2U, 0U, "before that atom"), one comment above it (it takes an expected error away).
- scripts/testdata/atom_reads/siteread_order_after.vpr{,.map}: cp from S/diag/new (both had been byte-equal to S/diag/join).

Evidence
- Build: only target cerastes-vir-selftest (-j 6, flock), rc 0; it recompiled selftest.cpp.o and linked that one program.
  sha256 before = after: cerastes afee9ae3..1b5d98, cerastes-fe 27a3a2ff..8cd1c.
- Self-test into S/diag/new: 6405 lowering cases, 2078 rejection cases, 0 problems.
- diff -rq S/diag/join S/diag/new: four files only.
  siteread_order_after.vpr: header only, lines @ L198 + @ L313 -> @ L197 (376 lines, was 377); body without `// expect` lines identical.
  siteread_order_after.vpr.map: 177 lines both; identical once column 1 of the old one is lowered by 1.
  siteread_owner_freed.vpr: header @ L247 -> @ L253, body identical.
  siteread_range_freed.vpr: header @ L108 -> @ L114, body identical.
- siteread_* (10 files of S/diag/new, memrun, 2 jobs): 10 passed, 0 failed, 0 skipped (S/il-analyst-X-siteread.log).
- Each expectation still catches (copies in S/il-analyst-X-mut, the row's `assert false` -> `assert true`; 0 passed, 3 failed):
  range_freed, L114 away: "wrong line: expected @ L114, got @ L123".
  owner_freed, L253 away: "wrong line: expected @ L253, got @ L262".
  order_after, L197 away: "wrong line: expected @ L197, got @ L312" (the body's row is reached once the entry row no longer ends the path).
- test_lint_viper.py StatedExemptionTests: 3 ran, OK. test_lint_mutate.py AtomReadRowClassTests (:4147): 4 ran, OK.
- scripts/format.sh --check: 201 files conform.

Not run: the full check, other suites, other tests. No counsel call. No process left.
