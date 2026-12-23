# edg-fork (an edg-backend instance), M4.7 session 3, phase 1: the fork series on the box

Read first: `$S/briefings/common.md`. Role `edg-fork`: reports `$S/edg-fork-report-<k>.md`, state `$S/edg-fork-state.md`, scratch
`$S/edg-fork/`. You own the fork worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-fork`, its tests,
`$W/internal/upstream/attribute-registration.md`, and your directories on the box. No file of `$W/src`.

**The goal.** The EDG fork series `cerastes-fntype` (four commits on the pin `f6ef17b29e`, tip `59c521cb6e`, local, never pushed)
lets a registered attribute stand after the parameter list of a typedef of a function type. Before it is merged into the
fork's `cerastes` and pinned, it must be shown to change nothing else: EDG's own suites, and everything cerastes emits.

**Read:** record 0076 item 12; `$W/internal/upstream/attribute-registration.md` §5.16; session 1's
`$W/internal/pending/m4.7/s1/edg-fork-report-2.md`; the box recipe `$W/internal/notes/side-sessions.md` lines 59 to 125; the scripts
`$W/internal/pending/m4.5f3/s2/tools/fork/box/` (`run.sh`, `cmp_run.py`, `shim/docker`); how an earlier lane did the same:
`$W/internal/pending/m4.5f3/s2/reports/edg-fork-report-3.md`, `-7.md`, `-9.md`; the cerastes lane: `$W/internal/pending/m4.7/s1/briefings/box.md`,
`$W/internal/pending/m4.7/s1/edg-backend-box-report-1.md`.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; its clock runs UTC+1: use `date -u`). Shared with others' CI: **24 jobs at
most in all outside 21:00 to 05:00 UTC**. Never touch other people's trees, containers or processes (`cerastes-vlibc-shim*`, `fedora`, `drone-*`,
`runner`, `cir-*`, `~/cerastes-e1e2`, `~/cerastes-s8`, `~/cerastes-m4.5d1`, `~/cerastes-vlibc-shim`). Containers always `docker run --init`, ours named
`m4.7-s3-*` or, for the suites, `cerastes-edg-*` (the shim). Record at the start: `uptime`, `free -g`, `df -h ~`, zombies (`ps -eo
stat,ppid,user,args | awk '$1 ~ /^Z/'`), `docker ps`.

1. **The two 64-bit suites at `59c521cb6e`.** `~/cerastes-edg-suites/` is gone: recreate it (`tree` from a bundle of the clone with
   the pin, the series and what the history needs; `runs`, `shim`, `run.sh`, `cmp_run.py`). `run.sh fntype 59c521cb6e 64 24
   changes,regressions,imported,edg,cwg,stdlib`, then `cmp_run.py` for both configurations. Expected: exactly the pin's own known
   differences (`edg_x86_64` 10: the eight `GH-postfunc*`/`GH-reg`/`GH-result-name*` `.rto` mismatches, `cwg1835`, `cwg2881`;
   `edg_x86_64_cp` 2: the two `cwg`), and the `GH-typedef-fn*` tests as recorded. **Any other difference is a STOP**: find
   which commit causes it (a run of the test at the pin and at the tip), report it, fix nothing before I answer. (The tests'
   recordings were made locally in session 1; a mismatch that is only a recording's path or build difference is reported too.)
2. **cerastes against the series** (it was never compiled in cerastes's macro configuration). On the box, in the lane
   `~/cerastes-m4.7/base` (at `c17d04a6`, clean, built against the pin; `d38b89dc`, the branch's tip, differs from it by documents only): a
   container `docker run -d --init --memory 120g --name m4.7-s3-edg -v ~/cerastes-m4.7/base:/work/cerastes -v <the series' tree>:/work/compiler
   ... cerastes-e1d:26.04 sleep infinity` with session 1's environment; `CERASTES_EDG_SRC=/work/compiler scripts/bootstrap.sh`
   builds it in `build/override/` beside the pin's `build/` (a tree of its own for the series, not the suites' build directory; it
   must be the root of a git work tree at `59c521cb6e`, clean). Then, both binaries of the same cerastes sources:
   - the baseline with `build/cerastes` and the run with `build/override/cerastes`: `scripts/regen_vpr.py --out <dir> --cerastes <binary>`
     and `scripts/vprdiff.py` (every `.vpr` and `.map` byte-identical); `scripts/rejections.py <out> --bin-dir ...` with `--base`; the
     raw outputs of every rejection, `internal/pending/m4.5f5/s4/tools/rejtexts.py` (compare as `$S/tools/analyze.py` does, after
     mapping the paths);
   - the walker goldens and the front-end tests against the series (`CERASTES_EDG_SRC=... scripts/run_tests.py` on the directories
     that hold them: `tests/README.md` and `check.sh` say which): the one `run_tests.py` run you may make, on the box.
   Expected: no difference at all: the new flag is set on no attribute of cerastes. **Any difference is a STOP.** Keep the baseline
   outputs on the box (`~/cerastes-m4.7/base/build/m47s3/base*`): Part E's proof compares against them.
   Steps 1 and 2 share the 24 jobs: run the suites first, or both at 12.
3. **Report 1** after step 1, **report 2** after step 2 (hand back only once, after both, unless a STOP comes first; write each report
   the moment its step is done). **Do not merge the series yet**: Audit F reads it now, and the merge comes after its verdict
   (phase 2, my next message). Say in report 2 what the clone `~/Documents/compiler` looks like (`git status`, the branch it is on, its
   worktrees; read-only), because phase 2 moves its `cerastes`.
Wait for box runs in the foreground (`ssh ... 'while ! test -e done; do sleep 20; done'` with a limit under 10 minutes, repeated), not by
background shells. Keep the box's build artifacts until I say otherwise: phase 2 and Part E use them.
