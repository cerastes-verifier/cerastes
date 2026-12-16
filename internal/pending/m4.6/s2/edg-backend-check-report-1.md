# edg-backend-check report 1 (local preflight; the box run NOT started)

Outcome: every preflight step is GREEN on the frozen b3 build (cerastes/cerastes-fe/cerastes-vir-selftest of build/m4.6/s2/frozen/b3/bin, sha256 identical to build/ [R: sha256sum]). Tree at 7f1b1e35 plus the uncommitted Part B working tree. No failure, nothing to report before the box run. The box run waits for Commit 2's hash.

All commands from the worktree, `. build/env.sh`, scratch/logs in build/m4.6/s2/edg-backend-check/. Never more than 5 verifier runs at once; one runner at a time.

| step | command | exit | result |
|---|---|---|---|
| self-test | `frozen/b3/bin/cerastes-vir-selftest <D>/selftest` (13.6 s) | 0 | 4474 lowering cases, 1181 rejection cases, 0 problems (check.sh's VIR_CASES_MIN is 4197: met) |
| new cases | copied the 16 `fql_widen_*` + 17 `str_*` (.vpr + .map) to `<D>/new` | | 16 + 17 = 33 files (66 with maps) |
| lowering cases through the harness | `python3 scripts/run_tests.py -j 5 --expect-passed 33 <D>/new` (1 m 20 s) | 0 | **33 passed, 0 failed, 0 skipped** (log run33.log) |
| lint, the 33 | `CERASTES_JOBS=1 python3 scripts/lint_viper.py <D>/new/*.vpr` | 0 | 33 files clean |
| lint, all self-test Viper (as check.sh) | `CERASTES_JOBS=1 python3 scripts/lint_viper.py <D>/selftest/*.vpr` (3 m 34 s) | 0 | 4474 files clean |
| token table | `CERASTES_TOKEN_CORPUS=build/m4.6/s2/b3/vpr:<D>/selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table` (78 s) | 0 | OK. The corpus is b3's regeneration of every program (11061 files, not a harness run: build/vpr is empty here) plus the full self-test output |
| walker oracle | `python3 scripts/walker_oracle.py -j 3` (8 s) | 0 | 136 goldens, 1924 facts checked, 0 failed |
| tree checks | `edg_tree.py check`, `edg_tree.py describe --verify-build`, `vlibc_tree.py check`, `vlibc_tree.py describe` | 0 each | EDG fork f6ef17b2 clean, vlibc 1636715f clean |
| docs | `scripts/build_docs.sh && check_doc_examples.py --html build/doc` | 0 | 30 html files, 547 code blocks, 0 problems (the antora step took 2 s: [I] cached) |

Not run: `scripts/bootstrap.sh --build-only` (would rebuild; nothing builds under a frozen binary), `check.sh`'s lint/check-headers/edg-configuration/harness self-test steps (not asked), the long tier, the box run.

Notes
- I ran `cerastes-vir-selftest --help` once by mistake: it treated `--help` as the output directory and wrote ./--help/ in the worktree root; I removed it (`rm -rf ./--help`), confirmed gone.
- The `.vpr` lowering cases run Silicon directly (run_tests.py `.vpr` tests); the binary matters only for the self-test that writes them.
- Processes: none of mine are running (checked: no run_tests/lint/oracle runners, no Silicon/cerastes verify).
- Box run still to do on the orchestrator's word with Commit 2's hash (briefing full-check.md steps 1 to 5); note the bundle base `d27523d1..m4.6` and the lane `~/cerastes-e1e2/base`.
