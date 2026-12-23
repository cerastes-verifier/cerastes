# edg-fork-m, phase 1: run U, the merge of upstream, run M

Read first: `$S/briefings/common.md` (`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1`). Role `edg-fork-m`; worktree
`F=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork` (branch `cerastes-m5b`, at `c7c4769bca`); build `$S/m/stock`; scratch
`$S/m/`; the resolutions `$S/merge-resolutions.md`; on the box `~/cerastes-m5b/edg-suites/`.

**Read:** the plan §0 ("The box"), §2 "M, the merge", §3 "Lane M" and "Audits" (Audit M2 reads your resolutions), §7;
`$W/internal/notes/m5b.md` F1, F2, "The machines and the tools"; `$W/internal/notes/side-sessions.md` lines 59 to 122 (the merge and the box session of
2026-12-06); the tools `$S/tools/fork/box/` (`run.sh`, `cmp_run.py`, `shim/docker`, this session's copies: root
`~/cerastes-m5b/edg-suites`, containers named `cerastes-edg-m5b-<label>-<pid>`); how an earlier lane reported a run:
`$W/internal/pending/m4.5f3/s2/reports/edg-fork-report-9.md`; commit messages of the earlier merge: `git -C $C show 6cd339c21f`.

**The box:** `ssh matt@clang4.cpp.al` (key `~/.ssh/id_rsa`; its clock is UTC+1: use `date -u`). Shared with others' CI and with other
sessions of this project. **Before every run: `docker ps`, `uptime`, `free -g`. Nothing of ours runs (no build, no suite) beside a container
named `*-check`: S16's full check `s16-check` was running at 03:20Z: wait for it, and do the merge meanwhile.** Copying files and git work there is fine.
24 jobs outside 21:00 to 05:00 UTC, up to 48 inside it if the load and the memory allow. Never touch others' trees, containers, images or processes (`~/cerastes-e1e2`,
`~/cerastes-m4.5d1`, `~/cerastes-m4.7`, `~/cerastes-s16`, `~/cerastes-s8`, `~/cerastes-vlibc-shim`; `drone-*`, `runner`, `fedora`, `cerastes-vlibc-shim*`, `s16-*`, `m4.7-*`).
Containers always `docker run --init`. A box run is waited for by bounded foreground calls that look for `run.sh`'s `done` file.

1. **The box lane.** A bundle of the clone with `cerastes`, `edgcpp/main` and the history they need → `~/cerastes-m5b/edg-suites/tree` (a clone from the
   bundle), `runs/`, `shim/`, `run.sh`, `cmp_run.py`. Record at the start: `uptime`, `free -g`, `df -h ~`, zombies, `docker ps`. Upstream changed its test
   tools in these 50 commits (`edgy`, `tests/.edgy`, the presets, configurations with inherited expectations: F1): read what changed (`git -C $C diff 7d987c9fcd
   edgcpp/main -- dev_tools/bin/edgy tests/.edgy CMakePresets.json cmake`), check that `run.sh`'s presets, base and configuration names still exist and
   whether `edg-exec` wants a newer `dev-env` image than `ghcr.io/edgcpp/dev-env:latest` there (pulling EDG's own image is allowed; removing any is not).
2. **The merge** (now, while the box is taken). In `F`: `git merge edgcpp/main` (`5f9fcbce53`; 50 commits since the last merge `7d987c9fcd`). Rule: where upstream took a fork
   fix, upstream's text wins; where both appended (`Changes`, `error_msg.txt`, expectation logs), both are kept; where upstream moved code that
   the fork changed, **the fork's change moves with it. A fork rule is never weakened to resolve a conflict**; a conflict whose resolution would change what a fork
   rule means is a question for the orchestrator (hand back). Then look past the textual conflicts: for each of the 20 source files both sides changed (F1), read
   upstream's diff beside the fork's and ask whether a fork check is still reached on every path (a new caller, a new early return, a moved evaluation).
   Fix-ups (a recording that upstream's change of output moves, a test upstream now has) are commits of their own after the merge commit. The merge commit's
   message in the style of `6cd339c21f` (each conflict and its resolution). Every conflict, every silent overlap you examined, and every fix-up goes into
   `$S/merge-resolutions.md` (file, both sides, the resolution, why): Audit M2 reads it.
   It must build natively with the wrapper (`$S/m/stock`), without new warnings in the fork's code; then run every `GH-*` test of `tests/tests/changes` with `sft2.py`
   (and `CPP=1`) and compare with the same run of a build at `c7c4769bca` (a detached worktree under `$S/m/`). **Hand back report 1 as soon as the merge builds and this
   comparison is read** (the orchestrator starts cerastes's rehearsal on the merge commit then); report 1 says what the box's state is.
3. **Run U** (when the box is free; it can come before the merge's end): unmodified upstream `5f9fcbce53`, the two 64-bit configurations, filters
   `changes,regressions,imported,edg,cwg,stdlib`: `run.sh U 5f9fcbce53 64 <jobs> changes,regressions,imported,edg,cwg,stdlib`. Upstream's own differences on this box are the
   baseline (six on 2026-12-06: `cwg1835`, `cwg2881`, `edg/gnats/21769`, `imported/gnu/cpp/coroutines/pr106188`, `torture/pr115905`,
   `torture/lambda-04-templ-parm`). **`cmp_run.py` must agree with `edgy`'s own summary on this run** before any later result is trusted: adapt the copy if the
   expectations' layout changed (inherited configurations), and say how.
4. **Run M:** the merge with its fix-ups. Expected: run U's differences and `changes/GH-postfunc-subst-error` cases 10, 11 and 14 in
   `edg_x86_64`, nothing else. Anything else: find the commit (the test at the parent and at the tip), report, **fix nothing before I answer**.
Hand back **report 2** after runs U and M: counts per suite and configuration, both difference lists, `cmp_run.py` against `edgy`. Keep the box tree
and the results of runs U and M (run T at the assembled tip compares the outputs of run U's failing cases). Phase 2 (the assembly of the lanes' commits, run T) is
a later message.
