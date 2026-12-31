# edg-backend-J, report 2 (part B: does the joined tree stand?)

**Verdict: it stands.** One thing the text merge had broken (below), repaired; nothing else red. No Silicon run.

## Results
- At `fd18dc90ea`: build, no warning. Lowering self-test 6402 cases, 2060 rejections, 0 problems; driver self-test 6319 checks.
- At `442d031b66` (rebuilt, no warning): lowering 6405 cases, 2078 rejections, 0 problems; driver 6319; `format.sh --check`; `run_tests.py --check-headers` 17489 of 17489.
- Static stages (at `fd18dc90ea` with the repairs), all green (S/static-summary.txt): trees, shellcheck, format, py_compile, check_paths, config_macros_table, check-headers, doc examples,
  vlibc contracts, mutate --validate, check_parts verify, the three edg-configuration scripts, shim_fingerprint, stdlib_macros, stdlib_values, walker oracle, build_docs, HTML examples.
- Token table: green over a regeneration of the joined tree (`fd18dc90ea`'s binaries, 21253 of 21253 files, tests/long removed) plus `442d031b66`'s self-test files.
- Lint suites on the joined scripts (`fd18dc90ea`): 365 classes, 4125 tests. **One class failed: `test_lint_mutate.BoundClassTests`, a merge artifact, not two rows' rules meeting.** Repaired; it and
  the Amount and Rank classes pass. No other failure, so no list of meeting rows. `test_run_tests.py` was not run whole (WiringCheckTests and the driver floor test passed; `test_check_parts.py` passed).

## Repairs
1. `scripts/lint_mutate.py`: the union had dropped `return out` from `rank_mutants` (M4.8) and `bound_mutants` (S19): git factors a common last line out of a two-sided hunk. My part-A line checks
   could not see it. Now checked by AST: every script definition that one side changed equals that side's; every document line is base + each side's difference (join-tools/astcheck.py, doccounts.py).
2. Floors: committed by you at 6402/2060/6319 (e5dcbe0621). **Uncommitted now: `check.sh` `VIR_CASES_MIN=6405`, `VIR_REJECTIONS_MIN=2078`** (S/edg-backend-J-repairs-2.diff; shellcheck ok).

## For you
- **`DRIVER_SELFTEST_MIN=6319` is this machine's count.** The library row's checks loop over the C++ libraries of the build (`src/driver/selftest.cpp` about 5528 and 5705-5725), and there is an
  `__APPLE__` branch: with fewer libraries (macOS in CI) the count is lower and `test_the_drivers_own_self_test_passes` would be red there. Not measured. Options: keep (exact here), or lower
  it to a count measured on the machine with the fewest libraries.
- W holds changes of tests that are not mine (46 modified, several untracked under tests/memory); I touched only check.sh now.
- **The library row is not on the rows' base** (`ff9789120b`, 6 code commits older than `6a648313a2`): cmpjoin would read its old Viper as its own change. I started `side.sh mainff ff9789120b`
  (detached) as its base for part C. Details in the state file.
- Running now, detached: S/join-tools/sides.sh (cxx) and another for mainff; lines in S/sides.log. Stop with S/tools/stopours.sh <pid> (`pgrep -f join-tools/sides.sh`). No other process of mine.

## Part C
Not started. My context is above 250,000 tokens (my estimate, about 300,000; I have no counter): **give part C to a fresh agent.** Its needs are in S/edg-backend-J-state.md, "PART C not started"
(file counts per side, the inverse tools and their order, the traps).
