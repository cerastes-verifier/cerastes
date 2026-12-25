# CI side session: make CI green again

Saved after approval as `.claude/plans/ci-side-green-ci.md` on the branch `ci` (worktree `.claude/worktrees/ci`).
Planned and run in one session (the owner, 2026-12-25): this session orchestrates, Sonnet agents implement, Opus audits.

## Context

CI has been red on every run since 2026-12-22 and no row owns it. I read the runs of 2026-12-17 to 12-25 (29 runs,
617 jobs) and the code. **The causes are five, not three, and two are not what the handoff says:**

| # | Cause | Evidence |
|---|---|---|
| 1 | **Seven tests reach the driver's 300 s on GitHub's 3- and 4-core runners** (the six of the handoff and `tests/run_contracts/atoms.cpp`). They hover at the limit: often one mode passes and the other fails. | nightly `6064d2ed`, push `3788b5f5`, today's nightly |
| 2 | **The "cancelled" macOS jobs never ran.** 44 jobs since 12-21, all macOS, all with GitHub's annotation "The job was not acquired by Runner of type hosted even after multiple attempts", after 15 minutes to 8 hours in the queue. ~~No job was cancelled for time.~~ (Corrected by Audit H1 during the session: since the check runs in parts, one job was: a Linux part of the large merge push `3452b1b6`, 6.1 h, 2026-12-24.) The organization is on the free plan (20 jobs at once, 5 macOS); the nightly asks for 55 jobs, about 220 job-hours, and holds all 20 slots for 11 hours or more (today a push waited over 4 hours for its 10-second first job). No other repository of the organization uses the pool. | `check-runs/<id>/annotations`; concurrency computed from every job's times |
| 3 | **`tests/scalar/pp_value_wraps_ok.c` is refused on macOS.** The rule is **not in `src/driver/`**: it is `system_constant` in `src/backend/annotation_checks.cpp` (line 5601), record 0011 item 4 (f). It accepts an object-like system macro only when its replacement is parenthesized; Apple writes `#define UINTMAX_MAX UINTMAX_C(18446744073709551615)`. Neither the pin move's plan nor S15's names that function. | the code; the job log |
| 4 | **New: `tests/memory/negative/register_asm_label.c` fails on macOS** (question 836's test, M4.7 session 7): `ebx` is no arm64 register, so the front end's `bad_reg_name` comes before cerastes's refusal. Still refused; the test is x86 only. | pushes `3788b5f5` and `cac04e8c`, macOS part 3 of 4 |
| 5 | **About to happen: jobs really cancelled for time.** The nightly's parts already take 4.6 to 5.0 h on macOS and up to 5 h 15 min on Linux (limit 6 h), before S14's tests are in `main`. | job times of the nightly of 12-24 |

**Unknown:** the macOS parts 3, 5, 7, 8 and `static` of the nightly have not run since 12-21, so more macOS-only
failures can hide there. Step 0 reads today's runs as they end.

**State beside this session:** `main` = `origin/main` = `eb69d67d`. `s14` (closed, five commits ahead, not merged)
rewrote `viper_mutate.py`'s `map_errors`, which the comparison fix touches. S15's session 1 is live in the worktree
`s15` on this workstation and runs the joint full check of `s14` + `s15` on clang4 tonight (by 22:00 New York). The
pin move starts after both.

## Decisions taken with this plan (approving it takes each recommendation; tell me which to change)

**1700. The slow tests (fail closed; no soundness content: only patience changes).** Record 0057 item 5 would move
them to `tests/long/`, which CI never runs, and the twin rule drags partners along. What I know of their speed:
`atoms.cpp` takes 84 to 101 s alone here and on the server, and on GitHub several pass in one mode and fail in the
other, so they sit near 300 s there. Step 0 times all seven alone.
(a) **Recommended: a time scale for hosted runners.** Each CI profile declares `time_scale` (4 to start); the harness
multiplies every time limit by it there (300 s becomes 1200 s). Everywhere else nothing changes, byte for byte. A hang
costs 20 minutes of one job instead of 5. (b) Move the seven to `tests/long/` by 0057: CI loses them, and each session
that adds a test near the limit turns CI red again. (c) Both.

**1701. The macOS jobs that find no runner (no soundness content).** I cannot prove why GitHub gives up on them; they
come both when the pool is full and when it is not. (a) **Recommended: a second small workflow that re-runs a CI run's
failed jobs when at least one job was never picked up by a runner** (at most three attempts in all). It needs
`actions: write` for that file only; it checks out nothing and uses no action. Cost: real failures of such a run are
re-run too. (b) Nothing automatic; you re-run by hand (`gh run rerun <id> --failed`). (c) A paid plan or a Mac of your
own as a runner: yours to decide, not built here.

**1702. The nightly's load (no soundness content; it lowers how often four toolchains are checked).** (a)
**Recommended: the four non-reference Linux profiles rotate, one a night**, beside the two references and Windows
every night; a dispatch still runs any of them. With 12 parts instead of 8 (cause 5) the nightly goes from 55 jobs and
about 220 job-hours to 40 jobs and about 125. (b) Keep all five Linux profiles nightly with 12 parts: 79 jobs, about
250 job-hours, the pool full for 12 hours or more every day. (c) Rotate weekly.

**1703. `pp_value_wraps_ok.c` on macOS (fail closed today; the fix has soundness content: it accepts a form that is
refused now).** (a) **Recommended: widen rule (f)'s first form in this session:** an object-like system macro whose
whole replacement is one application of a system constant maker to one plain number (`UINTMAX_C(…)`) is accepted, as
the same text written on the line already is (the second form, `UINT64_C(5)`). Record 0011 item 4 amended before the
code, an Opus audit, tests with a fixture system header that run on Linux too. A user on macOS meets this refusal with
`<stdint.h>`'s `UINTMAX_MAX` and `INTMAX_MAX`. (b) Split the test by platform and pin the macOS refusal as a stated
over-refusal; the rule waits for M8. (c) Leave it: macOS stays red.

**1704. `register_asm_label.c` (no `expect:` line of an existing test changes).** Its `c-only:` line gets
`; platform: linux` (the precedent `6064d2ed`), and a new `register_asm_label_macos.c` with `x19` pins the same refusal
on macOS; its `expect:` lines are pre-registered and first run in CI (question 160). **Any further macOS failure Step 0
finds:** the same split where a test names an x86 thing; anything that would change an existing `expect:` line, or
that shows the two platforms deciding a program differently, is a question to you.

**1705. Base, landing, evidence.** The branch `ci` is cut from `s14` (the comparison fix builds on its `map_errors`),
so it enters `main` after S14 does. **One joint full check** (your rule of 12-24): I tell you when `ci`'s last code
commit exists; if that is before S15's session starts its check tonight, please tell that session to merge `ci` in
place of `s14` (it contains it). Otherwise I run this session's own on clang4 after theirs ends. **GitHub:** local
runs cannot show a hosted runner's speed or macOS. After you push the branch (`git -C
/home/matt/Documents/cerastes/cerastes push origin ci`), I start one full check of the two references on it
(`gh workflow run`, 26 jobs) and the handoff says how to read it; it will end after this session does.

## The work

Every part is one commit on `ci`, cut by me after its checks; each commit is a split point. No Claude trailer, no push.

**Step 0 (orchestrator).** `git worktree add .claude/worktrees/ci -b ci s14`, submodules by `--reference`, the build;
read `.claude/agents/orchestrator.md`; a watchdog and a memory slice `cerastes-ci.slice`; today's CI runs read again
for macOS failures; the seven tests timed alone (both modes) to set the scale against GitHub's "over 300 s".

**Part A: the time scale (1700).** `scripts/run_tests.py` reads `CERASTES_TIME_SCALE` once: unset or 1 is today's
behaviour byte for byte (no `--timeout` on the command); 2 to 8 multiplies the driver's limit of an ordinary verify
test (`--timeout=<300k>`), a long test's `// timeout:`, and the harness's own `VERIFY_`, `SILICON_`, `FRONTEND_` and
`NATIVE_TIMEOUT_S`; anything else is a usage error. With the variable set, the run names the scale at its start and
lists its ten slowest verify runs at its end, so the first CI run gives the numbers to tune it.
`scripts/ci_toolchains.toml`: `time_scale` on every macOS and Linux profile, validated by `scripts/ci_profile.py`,
carried in the matrix; `.github/workflows/ci.yml`: `CERASTES_TIME_SCALE: ${{ matrix.time_scale }}` in the two jobs'
`env`, with the pattern tree and `CI_REFERENCE_PROFILES` of `scripts/test_run_tests.py` changed in the same commit.
Text: `tests/README.md` "Time limits", `doc/.../dev/testing.adoc`, records 0057 item 7 and 0016 (a new item).

**Part D: `check.sh` keeps going after a time limit (question 813).** `CERASTES_CHECK_KEEP_GOING` unset or 0: as
today. With 1: when the tests stage fails and **every** failed run is the driver's Silicon time limit, the later
stages run on the same output, then the lost tests run alone (`-j 1`, a Viper directory of their own, last, so that
`build/vpr` is whole for the lint), and the check ends with exit 1 and a last line naming what was lost and what
passed alone; it never prints "all green". Any other failure stops at once. Mechanism: `run_tests.py
--time-limit-report FILE` writes those runs and exits 75 when all failures are of that kind; `check.sh` reads the
status in an `if`/`else` (no `||`, no `set +e`); parts forward it (`scripts/check_parts.py`). The guards
(`CHECK_SH_TESTS_RUN` and the evasion rules in `test_run_tests.py`, the sandbox runs in `test_check_parts.py`) gain
the cases: default unchanged command for command; 75 goes on and ends 1; 1 stops; whole check, a part, the PR tier;
mutants of the new lines that would let a red end 0. CI does not set it. It replaces
`internal/pending/m4.7/s5/tools/box-rest.sh` and its copies. Record 0016 item 16 amended by a new item.

**Part G: the nightly's size (1702, cause 5).** `[parts] macos = 12, linux = 12`. A cadence `rotating` for the four
non-reference Linux profiles: the schedule (and a dispatch with no names) runs the `every` profiles and the one
rotating profile whose place in the file is the UTC day of the year modulo their number (`ci_profile.py`; `--day` for
its tests). Record 0053 amended.

**Part B: the re-run workflow (1701).** New `.github/workflows/rerun.yml`: on `workflow_run` of `CI`, `completed`;
`permissions: actions: write, checks: read`; one job, five minutes, no checkout, no action, one `run:` step with `gh
api`, the run's id and attempt through `env`. If the attempt is below 3 and a job of it was cancelled with no runner
and carries the "not acquired by Runner" annotation: `rerun-failed-jobs`. A run cancelled by you or by a newer pull
request carries no such annotation and is left alone. Guard: new `scripts/test_ci_rerun.py` pins the file whole and
runs its step against a stub `gh` (re-run once; not at attempt 3; not for real failures alone; not for a cancelled
run). It cannot fire before it is in `main`. Record 0016, a new item.

**Part C: the macOS-only test failures (1704).** As decided above, plus `tests/README.md`'s list of platform tests.

**Part E: `viper_mutate.py` counts (m4.8.md, "compares sets").** The base and a mutant are compared per (category,
file, C line) by the number of distinct Silicon errors mapped there, not by presence: a mutant that removes one of two
errors on a line is `lost` (killed), one that adds one on a designed error's line is `new`. The base's counts come
from a run of the unmutated Viper (as the wrapper of `internal/pending/m4.7/s6/test-mutator-d-report-2.md` did; the
wrapper itself was build scratch and may be gone). `judge`,
`judge_measure`, `map_errors`, `expected_mapped`; older result files still load. Self-tests for both shapes; proof on
M4.7 Part L's seven separation mutants (`pred_pair_places_apart_*`, `places_retie_*`): seven survivors become seven
kills, and no other verdict of that lane changes.

**Part F: rule (f) (1703).** In order: the amendment of record 0011 item 4 (f) written by me and read by `counsel`;
`system_constant` in `src/backend/annotation_checks.cpp` (the new form beside the parenthesized one: the replacement's
tokens are exactly a name, `(`, one plain number, `)`, the name a `system_constant_maker`, `system_reach` as before);
tests: a must-verify and a must-fail twin over a fixture system header (`-isystem`, `SystemFixtureTests`), and
refused neighbours (two arguments, a non-number, a maker that pastes written text, an own-file macro of the same
shape); `doc/.../verifying.adoc` line 1440's sentence and the message text in `paste_cause`; the proofs: every
existing Viper and map file byte for byte (`scripts/regen_vpr.py`), every refusal's raw output unchanged on Linux
(`internal/pending/m4.5f5/s4/tools/rejtexts.py`). **Audit F (Opus) before the commit:** can a condition now read
differently in the front end, GCC and Clang?

## Agents and files

| Agent | Model | Parts | Files it alone edits |
|---|---|---|---|
| harness (test-mutator) | Sonnet | A, then D, then G; a fresh instance per part | `scripts/run_tests.py`, `test_run_tests.py`, `check.sh`, `check_parts.py`, `test_check_parts.py`, `ci_profile.py`, `ci_toolchains.toml`, `.github/workflows/ci.yml`, `tests/README.md` |
| workflow (test-mutator) | Sonnet | B | `.github/workflows/rerun.yml`, `scripts/test_ci_rerun.py` |
| mutation (test-mutator) | Sonnet | E | `scripts/viper_mutate.py`, `scripts/test_viper_mutate.py` |
| tests (test-mutator) | Sonnet | C, F's tests | `tests/scalar/`, `tests/memory/negative/register_asm_label*.c`, fixtures |
| edg-backend | Sonnet | F's code | `src/backend/annotation_checks.cpp` (`system_constant` and one helper beside it, nothing else) |
| soundness-auditor | Opus (`model: opus`) | Audit H: the diffs of A, D, G and B, for one question: can a failure now end green, or a test stop running unseen? Audit F | none |
| `counsel` | Opus | the record text of F; the checkpoint before each commit | none |
| orchestrator | this session | briefings, records, pages' wording, every commit, status and handoff | `internal/`, `doc/` |

No Fable subagent call. Reports also go to `build/ci/s1/<role>-report-<n>.md`. Machine share while S15 is live: at
most 4 verifier runs at once here, in the slice; anything larger on the old computer, lane `~/cerastes-lanes/ci`,
after a look at its load. One `run_tests.py` runner at a time. `scripts/run_selftests.py` whole only in the full check.

**Around the others.** S15 (live) edits the lint scripts and adds classes to `viper_mutate.py` as functions of their
own: Part E touches only the four functions named. S14's two floor lines of `check.sh` and its
`TwoReadingsDriverTests` are left as they are. The pin move's `src/driver/two_readings.cpp` is not touched. In
`internal/handoff.md` this session rewrites only the "CI" bullet and adds its owner steps, and lists them at the end
for the merge.

## Verification

- **Each part:** its self-test classes by name (`python3 scripts/test_run_tests.py <Class>`, `test_check_parts.py`,
  `test_ci_rerun.py`, `test_viper_mutate.py`), `scripts/format.sh --check`, `run_tests.py --check-headers`,
  `check_parts.py verify`, shellcheck on `check.sh`.
- **Part A:** the seven tests through `CERASTES_TIME_SCALE=4 python3 scripts/run_tests.py <them>`; with the variable
  unset, the commands of a sample run compared with the base's, identical.
- **Part D:** one real run with keep-going on a tree where a test is made to reach the limit (`--timeout` of a long
  test lowered in a scratch copy), read to its last line and exit status.
- **Part F:** the two proofs above, the new tests in both modes, Audit F without a blocking finding.
- **The whole:** `CERASTES_LONG=1 scripts/check.sh` once, after the last code change: the joint check with S14 and
  S15, or this session's own on clang4 (1705).
- **GitHub (owed at the close, named in the handoff):** the dispatched run on `ci`: the seven tests pass and their
  times are in the log; `pp_value_wraps_ok.c` and both `register_asm_label` tests pass on macOS; every part ends
  inside 6 hours; what macOS failures remain are listed with their home. The re-run workflow's first real use comes
  after it is in `main`.

## Not built

CI does not set the keep-going mode or the long tier; the macOS PR tier keeps its 5 jobs; a paid plan or a runner of
your own; the slow tests are not made faster (M4.8's list has the diagnosed ones). Questions of this session: 1700 to
1729. Stop at the first split point after about 10 hours or a compaction; what is left then goes into the handoff
with this plan's part names.
