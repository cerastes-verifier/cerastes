# edg-backend report 5 (briefing 4)

## Ready (before A, B, C)
- `scripts/check.sh`: `VIR_REJECTIONS_MIN` 1795 -> 1796 (`VIR_CASES_MIN` 5615 unchanged); shellcheck clean on check.sh and tools/boxcheck.sh.
- boxcheck.sh against the briefing: lane ~/cerastes-e1f/base, container e1f-check, 24 jobs (refuses more), CERASTES_LONG=1, keep-going, E1F_IS_OURS=1
  guard: as briefed. `rest`'s three replaced strings occur exactly once in W's and m4.5e1f's check.sh. Changing steps still never run.
- clang4, read only, 06:21Z: load 26 (15 min 39), 172 threads, 226 GB available, 385 GB disk; e1f-check up 49 min, idle, init, 160 GB, oom_kill 0;
  lane at 87a88f54 (= m4.5e1f's tip), clean, submodules at the pins W has, bootstrapped today, all tools in the container; four EDG suite
  containers of others running; 0 zombies.
- Not run: any build, test, self-test or verifier run; V-0 on k2 and regen.lock not touched.

## Part A (snapshot l1; the orchestrator's name for the briefing's f1)
- Snapshot 081d3e04086a4b9dc623f1c850e807ba51b37737 (refs/tmp/e3-s1-l1), parent ca6caecaf8: src, tests, scripts, internal of W; 25 files against HEAD,
  +2223 -389.  Checkout l1-wt (detached), frozen/l1 (SHA256SUMS, README written after the build).  l1-wt/AUDIT-READY written 06:28Z, before the build.
- Lint files: the nine sha256 of lint-owner-report-2.md agree in l1-wt.
- src and tests of l1 against k2: only src/viper/selftest_cases109.inc (+26 -22).  scripts against k2: check.sh, the four lint files, testdata/fq.
- Build (-j 12, under build.lock): rc 0; 30 compiler warnings, all from third_party/edg, the same lines as k2's (k2's log has one CMake warning more).
- Self-test: 5615 lowering, 1796 rejection cases, 0 problems; 11230 files (5615 .vpr, 5615 .map) identical to base/st and to k2/st.
- format.sh --check: 176 files conform.  run_tests.py --check-headers: 14805 of 14805, 0 orphan goldens, 1 directory skipped.  Logs l1-logs/.
- tools/static-stages.sh in W (W's src, tests, scripts equal l1's; W's build already current): green (trees, shellcheck, format, py_compile, paths,
  headers, doc examples, vlibc contracts, mutate --validate, check_parts, edg config and options, vlibc headers, walker oracle 136 goldens 0 failed,
  docs build and HTML check).  It read internal/ and doc/ as they were at 06:32Z.  l1-logs/static-stages.log.
- Not run: any Silicon or verifier run, lint_viper over a corpus, the script self-tests, check.sh.

## Part B (briefing: snapshot l2, the join j1 in a scratch tree; W not touched)
- l2 = a5b464991344210fda7e7f084cedff4d293b46ad (refs/tmp/e3-s1-l2), parent ca6caecaf8; against l1 outside internal/: the four lint files (sha256 as in
  lint-owner-report-3.md) and tests/memory/negative/forall_old_kept_wrong.c.  format --check 176 files; check-headers 14806/14806, 0 orphans.
- j1 = 984b613e36ab460b039c6e55d4e2ce737e4a6703 (refs/tmp/e3-s1-j1, parents l2 and b9e3a22083).  Two conflicts, resolved through a temporary index:
  check.sh floors 5691/1796; selftest.cpp includes 108 then 109, define_least_cases then define_fqk_cases.  j1-wt, frozen/j1.
- Build: 30 compiler warnings, all EDG's.  format --check 177 files; check-headers 14884/14884, 0 orphans.
- Self-test 5691 lowering / 1796 rejections, 0 problems.  Against e1f g1/st: 11382 files compared, 0 differ.  Against ours (l1/st): 11230 common, 352
  differ, and they are exactly the 352 in which g1/st differs from our base/st (their least-share change): not an interaction.
- Regeneration (-j 4, 1100 s): 17906 of 17906 written.  Against g1/vpr: 17894 .vpr byte-identical; 17894 maps: 5187 differ raw, 0 with the worktree path
  normalized; only in j1: 12 .vpr + 12 .map (six new tests, C23 and C++20); MANIFEST 17906 entries against 17894.
- Merged lint's suites: test_lint_viper 3302 tests (8 shards) OK; test_lint_mutate 207 (4 shards) OK; test_viper_tokens 126 OK, 1 skipped.
- Merged lint over the quantifier files: j1/st 588 files clean; j1/vpr 2688 files (the 12 new among them) clean, 797 s at -j 1.
- Not run: rejections and raw texts of j1 (left to the full check).

## Part C (the joint full check)
- Started 2026-12-27T07:53:08Z on c8a2f7b72d (branch m4.5e3) by tools/boxcheck.sh (look, prep, run), E1F_IS_OURS=1: lane ~/cerastes-e1f/base (HEAD that
  commit, clean, EDG 9a224d16f2, silicon 6b540aa45e, vlibc 3d992b46b0), container e1f-check (init true, 160 GB), 24 jobs, long tier, keep-going.
- Green at 07:55:46Z: edg tree, vlibc tree, build, lint, edg configuration; then harness self-test.
- Its end: tools/boxwait.sh (read only; returns on build/joint-check.exit or a stopped container).  Then tools/boxcheck.sh status | fetch | clean.
