# harness-owner report 0 (Step K0), 2026-12-24 about 00:50Z

**Outcome.** K0 stands. No loop of the lint, edg configuration, walker oracle or docs stages, nor the VIR generation,
takes 60 s on one core here, so by the record's rule **K3 is only `walker_oracle.py` reading `CERASTES_JOBS`**.
One finding changes K1: a self-test rebuilds the real `build/`.

## (a) Time on one core

[R] `build/m4.7/s6/harness-owner/k0.sh`, output in `k0/times.tsv`. This workstation, 32 threads, **load 45 to 54**
(other sessions' checks), on the tree before the merge, one command after the other, each once; all exit 0.

| stage | command | wall s | user+sys s |
|---|---|---|---|
| lint | `bash -n` / shellcheck | 0.0 / 2.8 | 0.0 / 2.7 |
| lint | `format.sh --check` | 16.0 | 15.6 |
| lint | py_compile / check_paths | 3.1 / 2.0 | 3.0 / 1.9 |
| lint | `run_tests.py --check-headers` | 36.0 | 34.2 |
| lint | check_doc_examples / vlibc_contracts | 1.5 / 0.3 | 1.3 / 0.2 |
| lint | `mutate.py --validate` | 8.7 | 8.1 |
| lint | `check_parts.py verify` | 5.9 | 5.2 |
| **lint, all** | | **76** | |
| edg configuration | check_edg_config / check_edg_options / check_vlibc_headers | 0.6 / 7.2 / 2.5 (10 all) | 0.3 / 4.2 / 1.7 |
| walker oracle | `walker_oracle.py -j 1` | 31.7 | 25.5 |
| docs | build_docs / check_doc_examples --html | 9.0 / 1.9 (11 all) | 5.9 / 1.8 |
| vir self-test | generation only (5144 cases) | 35.5 | 31.1 |

[R] The harness self-tests, from the last full check's log (`internal/pending/m4.7/s5/full-check/check.txt`, the box,
one after the other): run_tests 1475 tests 1206 s; walker_oracle 79 / 25 s; lint_viper 2849 / 1733 s;
viper_tokens 121 / 91 s; lint_mutate 129 / 821 s; lintcmp 13 / 1 s; viper_mutate 76 / 26 s; mutate 299 / 24 s;
vlibc_contracts 190 / 0.4 s; object_identity 45 / 8 s; check_paths 33 / 5 s; check_parts 50 / 118 s.
[I] The corpus lint (about 30 minutes) and the VIR cases' lint are K2's. The box's log has no time per stage.

## (b) Classes that assert on time or wait on it (lines of the merged tree where the file changed)

| suite.class (lines) | what | what I do |
|---|---|---|
| test_run_tests.NothingLeftBehindTests (284-1178; `PID_WAIT_S` 293, `BOUND_S` 791) | a 1 s timeout must kill within 3.5 s; 10 s and 5 s waits | alone |
| test_run_tests.VprLockTests (15036-15098; 15068) | a second run refused within 5 s | alone |
| test_mutate.RunTests (702-1032; 830) | a 1 s verifier limit that the other fake runs share | alone |
| test_mutate.ProgressTests (1947-2072; 2032, 2059) | 20 s and 30 s deadlines on progress lines | alone |
| test_viper_tokens.FormTests (341-421; 410) | `TIMEOUT` 0.5 s | alone |
| test_run_tests.DiagRunTests 10670, RefusedRunTests 13534, VerifyRunTests 15389 | 1 s limit on ONE fake that sleeps 30 s: a slow machine cannot change the verdict [I] | pooled |
| test_check_parts.SandboxTests (262-631) | `timeout=300` on a sandboxed check.sh | pooled |

No other class of any suite waits on the clock [R] (a scan of the twelve files for time, sleep, wait, join,
communicate, signal and timeout words: `harness-owner/timescan.txt`, taken before the merge).

## (c) State on disk that two units could share

| what | who | what I do |
|---|---|---|
| **the real `build/`**: `bootstrap.sh --build-only` rewrites `build/env.sh` (truncate), `toolchain.env`, `compilers.stamp`, configures and relinks `build/cerastes` | test_run_tests.BootstrapGitEnvironmentTests (13271-13337, merged line numbers) [R] strace: `env.sh` opened `O_TRUNC` at 19:40:44 local | **alone**: every other unit reads `env.sh` |
| `build/vpr` read (optional globs, 28014 and 30972) | test_lint_viper | pooled unless the traced unit run shows a writer |
| temporary directories with unique names under `build/` | FakeGoldenRelativePathTests (2054), test_vlibc_contracts.Base (67-91, `build/m4.5d1/`) | nothing: `mkdtemp` |
| `build/vpr.lock` | VprLockTests patches `VPR_DIR`; the verifier fakes patch it too (`VerifierMixin`) [R] | nothing |

**Not yet measured:** the writes of every class. A traced run of the suites was at `test_run_tests` when the merge
landed and I stopped it (nothing of mine left running; the JVMs left in `ps` were the edg-backend's and m5b's).
The first run through the runner is traced per unit; report 1 has the result.

**For the orchestrator now** [R]: `python3 scripts/test_run_tests.py` in `$W` runs the real bootstrap, without
`build.lock`. Whoever runs it rebuilds `build/cerastes` under the others (common rule 4). Mine ran at 00:40Z,
before your merge (00:43Z) and boot, so the two did not overlap.
