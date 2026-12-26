# harness-g report 1: Part G, the nightly's size (decision 1702, question 1712)

[R] = read or run by me in this session, [I] = inferred. Counsel calls: none. Nothing committed.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## State
Built. All self-test classes I ran are green. ONE required check is RED for a file that is not mine:
`run_tests.py --check-headers` exits 1 (14069 of 14070 ok): `tests/scalar/negative/pp_paste_forms_unseen_c.c`
(untracked, written 15:31Z) has `// mode: c23` without `// c-only: <reason>`. It needs that line (no expect line moves).

## The rule as built [R]
- `ci_toolchains.toml`: the four profiles `ubuntu-26.04-clang20-gcc15`, `-clang22-gcc14`, `-gcc15-build`,
  `ubuntu-24.04` are `cadence = "rotating"`; `[parts]` macos 12, linux 12, pr_linux 6 (pr_macos 4, long false).
  Header and both [parts] comments rewritten (the "starts as dispatch, becomes rotating" sentence included).
- `ci_profile.py`: `rotating` admitted (`nightly` stays valid, no profile has it). The schedule, and a dispatch with no
  names (blank or only commas/blanks), run every + nightly + ONE rotating: index among the rotating profiles in file
  order = UTC day of year % their number. Names and `all`, pushes and pull requests: unchanged. None rotating: nothing added.
  New: `chosen_names`, `takes_a_turn`, `utc_day_of_year(now=None)`, `rotating_of`, `select(..., day=None)`,
  `matrix --day N` (ASCII 1..366, no leading zero/sign/space; anything else exit 1, stdout empty; accepted and without
  effect on other events). The choice goes to STDERR, one line:
  `ci_profile.py: day 1 of the year (UTC): the rotating profile of this run is ubuntu-26.04-clang22-gcc14`.
  stdout is still exactly the three `name=json` lines (the workflow appends it to $GITHUB_OUTPUT).
- `ci.yml`: header comment lines only; command line and every active line unchanged (guard green).
- `tests/README.md`: "Three workflows run in CI" (rerun.yml named, 0016 item 19) in one Edit; the cadence list with `rotating`.
- `check_parts.py`: not changed by me (no need).

## Pinned numbers changed (all in self-tests) [R]
- test_check_parts.py: (pr_macos, pr_linux) (4,4)->(4,6); new pin (macos, linux) = (12,12); parts_of(pr) linux 4->6 parts;
  PR split per platform macOS 4 / Linux 6; "eleven check jobs" 11->13; `matrix` command: push Linux tests-K-of-6, schedule
  and dispatch tests-K-of-12 (now both platforms); `len(parts linux)` 9->13 (and macos 13); two tests now loop days.
- test_run_tests.py: the literal `linux=` line of the push matrix, 4->6 parts.
- Synthetic `tests-K-of-8` names and the synthetic `good` parts tables stay (they are not the real file). No "55" was pinned.

## New self-tests [R]
CiProfileTests: rotating admitted (with exclusions; nightly still valid); schema mutations `Rotating`, `rotate`; a
reference at `rotating` refused; Windows cadence list. CiSelectionTests (8 new tests): every day 1..366 for schedule and
empty dispatch over a synthetic file with rotating profiles between others; one/no rotating; names/all/push/PR unaffected;
UTC day (other zones, leap year); the real command under TZ=Etc/GMT-14 and Etc/GMT+12 (a local-time day is caught at any
hour); real file days 1..8: 13 + 26 + 1 = 40 jobs, two days each, file order; push = 5 + 7 + 1 = 13; `--day` refusals;
no stderr line for names/all.
22 weakened copies of ci_profile.py and the toml (scratch tree, removed): 22 killed (harness-g/weaken.txt, weaken.py).

## Commands [R]
- `python3 scripts/test_run_tests.py CiProfileTests CiSelectionTests CiGuardTests ProfileExclusionTests RealDocTreeTests
  DocumentationTests HermeticEnvironmentTests SystemFixtureTests`: Ran 103, OK, exit 0.
- `python3 scripts/test_check_parts.py`: Ran 62, OK, exit 0 (154 s). `test_ci_rerun.py`: Ran 42, OK.
- `py_compile` of the four .py files, `ci_profile.py check`: exit 0.
- `check_parts.py verify`: 14070 test files, 48 long: a partition for N in [1..9, 12], exit 0.
- `run_tests.py --check-headers`: exit 1 (above).
- SystemFixtureTests was green at the end; no sysfix_auditf_* header in the fixture directory then.

## Matrices (`matrix --event ... `) [R]
| call | macOS | Linux | Windows | total |
|---|---|---|---|---|
| schedule, day 1 | macos-27 x13 (static, tests-1..12-of-12) | ubuntu-26.04 x13 + clang22-gcc14 x13 | 1 | 40 |
| schedule, day 2 | macos-27 x13 | ubuntu-26.04 x13 + gcc15-build x13 | 1 | 40 |
| schedule, clock (day 359 today) | macos-27 x13 | ubuntu-26.04 x13 + ubuntu-24.04 x13 | 1 | 40 |
| push | macos-27 x5 (static, 1..4-of-4) | ubuntu-26.04 x7 (static, 1..6-of-6) | 1 | 13 |
| dispatch all | macos-27, macos-26: 26 | six Linux profiles: 78 | 1 | 105 |
| dispatch `ubuntu-24.04, macos-27` | 13 | 13 | 0 | 26 |
Stdout shape (dispatch `windows-wsl2`):
    macos=[]
    linux=[]
    windows=[{"profile":"windows-wsl2","runner":"windows-2025","jobs":4}]

## Test files per part (the universe minus the 48 long ones, 14022; same on both platforms) [R]
N=12: smallest 1122, largest 1220. N=8 (before): 1681 to 1800. PR tier files: N=6: 2306 to 2388; N=4: 3454 to 3561.

## Not run
check.sh, run_selftests.py, the whole test_run_tests.py, anything on GitHub. No verifier run.

## Unsure / worth a look (for the audit's "can red end green, or a test stop running unseen")
1. "Re-run ALL jobs" of a nightly on a later UTC day re-runs `profiles`, which takes that day's turn: the toolchain that
   failed is not run again and the run can end green (attempt 1 stays red in the history). "Re-run failed jobs" keeps the
   matrix, `profiles` having succeeded [I: GitHub's behaviour, not tried], and is what rerun.yml does. Closing it would
   need ci.yml to hand a day fixed by the run; I left the command line alone as briefed. Worth a sentence in the record.
2. A rotating toolchain is checked every fourth night; to check one now, dispatch it by name (an empty dispatch runs only
   today's). At a non-leap year's turn index 1 runs Dec 31 and Jan 1 and the longest wait is 5 nights. A schedule GitHub
   drops skips that turn.
3. macOS wall clock [I]: with 5 macOS jobs at once (the plan's figure), 13 macOS jobs of about 3.5 to 4 h are three waves,
   some 9 to 11 h, with 8 jobs queued (before: 9 jobs, 4 queued). Twelve parts buy distance from the six hours, not a
   shorter macOS night, and more queued macOS jobs may mean more "not acquired by Runner" drops. The owner decided 12;
   the first nightly will show it. rerun.yml covers drops up to the third attempt.
4. The part times in the toml's comments are estimates and say "not measured".

## Outside my files (not changed)
- `tests/scalar/negative/pp_paste_forms_unseen_c.c`: add `// c-only: ...` (above).
- `doc/modules/ROOT/pages/dev/testing.adoc`: line 266 (cadences: add `rotating` and its rule); 272-278 (PR tier: macOS
  five jobs, Linux seven, tests-K-of-6 on Linux; `pr_linux` 6); 281-286 (nightly: `every`, `nightly` and one `rotating`;
  `tests-1-of-12` to `tests-12-of-12`); 287 (an empty dispatch takes one rotating profile too); 340 (the example profile
  is `cadence = "rotating"` in the file now); 356 ("Move it to `rotating`").
- Records (orchestrator): 0053 item 4 (and its `starts as dispatch and becomes nightly`): the value `rotating`, the rule,
  `--day`; 0016 new item: parts 12/12, pr_linux 6, a nightly of 40 jobs, a push of 13 (items 15 and its "4 and 4: eleven
  check jobs", "about 56 jobs" are the old figures).
- `.github/workflows/ci.yml` line 52, older than this session: the comment says 06:00 UTC, the cron is 07:00. Not a
  header line, left.

## Files (mine, unstaged)
W/scripts/ci_toolchains.toml, W/scripts/ci_profile.py, W/scripts/test_run_tests.py, W/scripts/test_check_parts.py,
W/.github/workflows/ci.yml (comments), W/tests/README.md. The last four also hold Part D's or earlier hunks; my own delta
is against the copies in W/build/ci/s1/harness-g/before/.
