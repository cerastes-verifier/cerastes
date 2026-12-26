# edg-backend-g, report 1: the joint full check on clang4, prepared (boot ended green; NO check started)

## Outcome
- [R] The FULL `scripts/bootstrap.sh` in container `s15-check` ended with exit 0: 2026-12-25 20:09:32Z to 20:12:26Z (2 min 54 s; 24 build jobs, `--memory 160g`, `Init` true, memory peak 5.7 GB, `oom_kill 0`). Its log was read whole: the only warning lines are `node v22.22.1 found; doc/.node-version asks for 26` (bootstrap.log) and EDG's / Silicon's own compiler warnings (`cerastes-build.log`: 30, none outside `third_party/edg`).
- [R] Lane `~/cerastes-s15/base` is at `1855e26f1b`, clean, submodules at their pins (edg `c8a18a5c47`, silicon `6b540aa45e`, silver `f02e701063`, vlibc `3e4d20f8fe`). Boot id `a1d25e47-b727-4e08-a4fd-f8f139dd22b0`.
- [R] The container is left running and idle (`docker-init` and `sleep infinity` only). No process of mine is left on the workstation.
- [R] **The check was not run.** Script: `tools/boxcheck.sh` (`bash -n` and shellcheck clean; the generated remote scripts too, but one SC2015 info on a `A && B || { exit; }` guard that does what it says).

## Does check.sh build what changed since the bootstrap?
[R] Yes: `scripts/check.sh`'s own `build` stage is `scripts/bootstrap.sh --build-only` (incremental ninja for EDG and cerastes, Silicon only if its stamp is stale). `run` therefore calls `check.sh` alone. `--build-only` would stop on a missing pinned tool or stale `doc/node_modules`; the full bootstrap has provided both, and Commit 2 moves no pin [I].

## The next steps (on your word)
```
S/tools/boxcheck.sh update      # after Commit 2: bundle, checkout --detach, clean tree, pins; refuses a busy container
S/tools/boxcheck.sh run         # 48 jobs; returns at once
S/tools/boxcheck.sh status      # read only, as often as wanted
S/tools/boxcheck.sh rest        # only if the tests stage is red
S/tools/boxcheck.sh fetch ; S/tools/boxcheck.sh clean
```
`run` refuses: a lane not at the branch tip or not clean; a bootstrap that did not end 0; a container that is not ours, idle and with an init; an existing `build/s15-check.log`; a 1-minute load above 100 (a fourth argument raises it: I would tell you first); more than 24 jobs outside 21:00 to 05:00Z. So **48 jobs cannot start before 21:00Z**.
Exit code and end time: `build/s15-check.exit`; stage lines carry their time; `status` prints the cgroup's `oom_kill` count and every FAIL block.
`rest` acts only when the check ended red AT the tests stage: it rewrites `check.sh` (tests and harness self-test left out) and runs the later stages on the same `build/vpr`, THEN the failed test files alone at `-j 1` (that order: a rerun empties `build/vpr`; an empty list runs nothing). It does not ask that the failures be time limits: read them. A red stage BEFORE the tests (lint, configuration, harness self-test) is not covered.

## What was exercised
[R] Run for real: `look`, `prep`, `boot`, `update` (same commit), `status`, `fetch`. `run`'s guards on the box with the start cut off (it refused at 20:14Z: "more than 24 jobs outside 21:00 to 05:00 UTC"); the busy check refused during the bootstrap and passed after; `rest` refused ("the check has not ended"); `rest`'s rewrite of `check.sh` tried on the local file (three lines differ).
Not exercised: the start in `run`, the body of `rest`, `clean`.

## The box
[R] Load 9 to 25 between 20:05Z and 20:14Z; 231 to 235 GB available; 362 GB disk free. Other users' `cir-*` containers come and go by the minute; none touched. 6 zombie `ld.mold` of user `matt` were there before anything of ours was created: children of a `sleep 3000` that is not ours; left alone.

## Counsel calls
None.
