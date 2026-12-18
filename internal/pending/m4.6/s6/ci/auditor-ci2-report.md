# Re-read CI2 (M4.6 session 6): the fix of audit CI's B1, S1, S2, S3 — soundness-auditor report 1

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 (uncommitted over HEAD 0190b331).
[R] = reproduced by me; [I] = inferred from reading, not run. The fix's two diffs are the working tree's state [R: fresh
`diff -u before/ now` equals fix-check.diff and fix2.diff].

## Verdict: PASS on the blocking criterion. Blocking list: empty.
B1 is closed, S1 to S3 are closed, the default path is HEAD's plus the two added commands, the test_run_tests.py edit
weakens nothing. One NEW finding outside the fix's diff, fail-closed but it stops the nightly from ever being green: F1.

## New finding (not from the fix; fix before the commit)

F1. should fix, fail-closed — scripts/test_run_tests.py:16481 (`LongTierWiringTests.run_head`), reached from
    scripts/check.sh:126 in the part `static`.
    `run_head` runs the head of the real check.sh with `os.environ` minus CERASTES_LONG and CERASTES_CHECK_BASE. That head
    now holds check.sh:52-56 (`part=...`, `check_parts.py validate`, the `part ... of the check` line), and
    CERASTES_CHECK_PART is not dropped. ci.yml:99 exports CERASTES_CHECK_PART at job level, so the static job's
    `python3 scripts/test_run_tests.py` inherits `static`.
    [R] `CERASTES_CHECK_PART=static python3 scripts/test_run_tests.py LongTierWiringTests WiringCheckTests`:
    FAILED (failures=7, errors=1), all in LongTierWiringTests. The same command with the variable unset, empty, or with
    CERASTES_LONG=0 / CERASTES_CHECK_BASE set (a PR job's environment): OK each time.
    Consequence [I, check.sh not run whole]: every `static` job is red at the harness self-test every night, and the
    stages after it in that part (token table, walker oracle, docs) are never reached. No false green; the split nightly
    cannot pass. The first audit listed these classes as not run, which is why it was not seen.
    Fix: add "CERASTES_CHECK_PART" to the names dropped at 16481 (one word), and run test_run_tests.py once with
    CERASTES_CHECK_PART=static in the environment.
    Not determined: whether other classes of test_run_tests.py, or the other ten self-tests of the stage, also fail with
    a part in the environment. I ran two classes and test_check_parts.py (34 OK under
    CERASTES_CHECK_PART=static CERASTES_LONG=0 CERASTES_CHECK_BASE='' [R]). The whole harness stage run once under
    that environment on the box settles it.

## The three questions

(1) B1 closed — yes.
- [R] My own sandbox (logging stubs, real check_parts.py for validate/runs), 430 injected runs over static,
  tests-1-of-3 and long (CERASTES_LONG=1), all 8 stage questions: exit 1, 2, 3, 120, 126, 127, 255 with no output;
  `no` or `yes` printed and then a non-zero status (1, 2, 120); SIGKILL, SIGTERM, SIGSEGV, SIGINT, SIGPIPE, with and
  without `no` flushed first; an uncaught exception; status 0 with no output, an empty line, `maybe`, `No`, `NO`, `n`,
  `0`, `false`, `nope`, `*`, `no ` , ` no`, `no\r`, `yes\nno`, `no\nyes`, `no` on stderr only, stdout closed.
  Fail-open (exit 0, a `green` line, or the run reaching `edg_tree.py describe`): 0 of 430.
- [R] Control: the same injections on before/check.sh are fail-open in 18 of 18 (static, exit 1 / 2 / SIGKILL).
- [R read] scripts/check.sh:60-77: `local` is on its own line, so the status at :65 is the helper's; `exit 1` runs in the
  main shell at all eight call sites (:90, :115, :124, :143, :149, :186, :197, :202 are plain `if` / `elif`, none in a
  subshell, pipeline or substitution). scripts/check_parts.py:266-268 prints `yes`/`no` and returns 0; errors return 2.
- The only status-0 output read as "no" is the word `no` followed by newlines only.
- [R] The repository's test finds a weakened `runs()`: the old one-liner, status ignored, an unknown answer read as no,
  `return 1` instead of `exit 1`, a call site in a subshell, a call site with `|| false` — all found by
  `test_the_stage_question_cannot_fail_open`. One variant is not (T1 below).

(2) S1, S2, S3 closed, nothing weakened; the default is HEAD's plus two.
- Default [R]: HEAD's check.sh against the working tree's in 10 environments (default, PR tier, CERASTES_LONG 1 / 0 /
  '' / 2, 1 with the PR tier, CERASTES_CHECK_PART='' alone, with the PR tier, with LONG=1): same exit status,
  byte-identical stdout and stderr, same commands in order with the same CERASTES_REQUIRE_E2E state per command,
  except `check_parts.py verify` (after `mutate.py --validate`) and `test_check_parts.py` (after `test_check_paths.py`).
  37 commands at HEAD, 39 now; no stage question is asked. A PR job's new environment (LONG=0, PART='', a base)
  equals HEAD's PR run [R].
- S3 [R]: `DEFAULT_COMMANDS` (scripts/test_check_parts.py:328) filled in, minus the two added, equals HEAD's command
  list in order. Mutations found by the pinned lists: a default command gated on `$part`, two swapped, one dropped,
  one added, `runs()` answering no without a part, the PR tier's token table ungated, a self-test dropped in the PR
  tier. Residual: S3r below.
- S2 [R]: the 31 long tests are exactly the tests whose Viper lands under `tests/long/` (0 of 10512 disagree), so
  check.sh:191 removes the long tier's Viper and nothing else. Removing the `rm`, moving it before the regeneration,
  or widening it to `build/vpr-regen/tests` each fail the corpus test. The corpus test is not vacuous on a short
  corpus: it requires table == tokens seen (scripts/test_viper_tokens.py:581-593) [R read].
- S1: ci.yml:101 and :182 set CERASTES_LONG from the part; scripts/ci_toolchains.toml:177-178 says so; `long = false`
  stays. [R] The guard accepts ci.yml as it is and reports ci.yml as it was before the fix (2 problems; I did not print them, presumably the missing
  key). [I] GitHub's evaluation of the expression for an entry without `part` (expected '0') was not run; actionlint
  is not installed. Every wrong value is refused: check.sh:36-46 and check_parts.py:107-112 [R read].
  Setup scripts do not refuse a set CERASTES_LONG on macOS or Linux; scripts/ci-wsl.sh:60 does, and the Windows job
  does not get it [R grep].

(3) The test_run_tests.py edit weakens no guard — yes.
- [R] Against the before copy it removes one line (the env pin, replaced by the same pin plus CERASTES_LONG) and adds
  nine: the constant (:5817), the key (:5888), five mutations (:6625-6629). No expectation is loosened.
- [R] `python3 scripts/test_run_tests.py CiGuardTests`: 28 tests OK. My own 14 mutations of ci.yml, each in both jobs
  (28): always 1, always 0, unquoted 1, both arms 1, inverted, arms swapped, another part, removed, commented out, a
  second key, a step-level env on the check step, `CERASTES_LONG=1 scripts/check.sh`, `|| true`, continue-on-error —
  all 28 reported by `ci_workflow_problems`.

## Should fix / notes

S3r. should fix (small) — scripts/test_check_parts.py:236-277 (the stub) and :328. The stubs log commands, not their
     environment, so `export CERASTES_REQUIRE_E2E=1` (check.sh:125) is outside the pinned list. [R] Wrapped in
     `if [[ -n "$part" ]]; then ... fi`, it passes both `test_the_default_run_is_the_whole_check` and
     `test_run_tests.check_sh_problems` (whose `^\s*export` regex cannot see a gate): the default run's end-to-end
     self-tests would then skip instead of fail when the toolchain is missing. Removing the line outright is found (by
     check_sh_problems). Fix: have the stub log the variable and mark it in the list from `test_run_tests.py` on.
     Same blind spot, lower value [R]: the `bash -n` loop and the `command -v shellcheck` test gated to a part pass
     both guards (shellcheck itself still runs and is pinned). The VIR floor gated to a part is found.
T1.  note — scripts/test_check_parts.py:401-417 has no mode "answers `no`, then fails". [R] `local answer="$(...)"` on
     one line (status masked) passes the test; shellcheck fails it (SC2155, status 1), so the lint stage stops it.
N1.  note, still owed from audit CI — `regen_vpr.py --out` plus the token test of the part static have never run.
     The agent's point stands: a default run with CERASTES_LONG=1 has a wider corpus than static's.

## Commands the briefing names
- [R] `shellcheck scripts/check.sh`: no output, status 0. `bash -n`: ok.
- [R] `python3 scripts/check_parts.py verify`: "10512 test files, 31 long: a partition for N in [1, ..., 9]", status 0.
- [R] `python3 scripts/test_check_parts.py`: Ran 34 tests, OK (57 s; 31 s on a second run, under the static job's environment).
- [R] `python3 scripts/ci_profile.py check`: status 0.

## Not run
- scripts/check.sh whole, any verifier or Silicon run, regen_vpr.py, anything on GitHub, actionlint.
- test_run_tests.py whole, and its classes other than CiGuardTests, LongTierWiringTests, WiringCheckTests (the agent's
  92-test figure for six classes is not reproduced); test_viper_tokens.py.
- Fault injection for tests-2/3-of-3, and for commands other than the stage question (audit CI did those).

## Housekeeping
- Time: over the 20-minute box (the 430-run matrix alone took 398 s at one process).
- Nothing written in the repository; every Python run had bytecode writing off and TMPDIR in my scratch directory. One
  of my shell lines had a stray backquote and printed "command not found"; it ran nothing else.
- No process of mine is left; no sandbox directory is left.
- My scripts and outputs: /tmp/claude-1000/s/148884288000/scratchpad/ci2/ (inject2.py, b1-out.txt, before-out.txt,
  default-out.txt, mut.py, mut-out.txt, extra2.py, extra-out.txt, yml_probe.py, part-env-out.txt).
