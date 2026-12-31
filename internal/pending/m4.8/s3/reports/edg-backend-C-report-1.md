# edg-backend-C, report 1: the full check is prepared, not started. Both lanes built at c7c45aa791, both smokes green.

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3 ; D = S/check ; all detail: D/README.

## Commands (C on branch m4.8, everything committed; stop cerastes-m4.8-mut first)
    D/box.sh start C          # clang4, 24 jobs: static long libcxx tests-{1,2,4,5}-of-7
    D/local.sh start C        # here, 12 jobs: tests-{3,6,7}-of-7   (refuses under 36 GB available, /tmp >= 12 GB, java > 8)
    D/wait.sh                 # background; 0 all ten green, 1 new FAIL / red part / dead runner, 2 after 6 h
    D/box.sh status ; D/local.sh status
    D/box.sh drop PART | add PART ; D/local.sh drop PART | add PART
    D/box.sh fetch ; python3 D/table.py D/logs/local/{tests,static,long,libcxx}*.log D/logs/box/{tests,static,long,libcxx}*.log
    D/box.sh clean ; D/local.sh clean

## Estimate
clang4: static 45-55 min, long 55-65, libcxx 4, tests parts 26-36 each: about 3 h 45. Here: 56-65 min a part: about 3 h.
Together 3 h 30 to 4 h 30. An estimate from the last check's part times plus what was added; nothing of a part was timed.

## Image (cerastes-e1d:26.04)
Has g++-16, clang-21, libc++-21, libstdc++-15/16 headers. Lacks g++-15 (box.sh boot installs it in our container: 15.2.0-16ubuntu1,
no upgrade; done) and g++-14 + libstdc++-14-dev (not added: not needed on this profile; it would add a library row). CI installs one
GCC and one clang per profile with apt in scripts/ci-linux.sh.

## Ran
- box.sh prep, boot 24 160g (exit 0, 3 min 25 s), smoke; local.sh prep, boot (6 jobs, exit 0, 1 min 45 s), smoke.
- Smoke, both: stage `edg configuration` commands + edg_tree/vlibc_tree check + 5 test files (24 passed, 0 failed, GCC/clang native-ok),
  through memrun here (-j 2). shim_fingerprint 0 not allowed; stdlib_macros 0 not listed; stdlib_values 0 red.
- wait.sh 45 s (no event), both status, shellcheck D/*.sh clean.

## Not run
start, update, queue, add, drop, fetch, clean; wait.sh's green/red ends; any part; the self-test suites.

## Risks of a red without a tree defect
Long limits (S21's six long files run on clang4 at 24 jobs for the first time; the tightest: owning_field_loop_taken_second.c 2,400 s
against 482 s and once over 600 s on a loaded box); box load (600 s a run in tests parts: stop the mutation run); memory of S21's long
tests at 24 jobs unmeasured (watch mem-gib in D/logs/wait-samples.log during `long`); the three new self-test suites in this arrangement;
/tmp here. -Xss256m: no memory concern (Q report 1: no cost seen; last peak 86.9 of 160 GiB).

## Left standing
clang4: container cerastes-m4.8-check (running `sleep infinity`, idle, 160 GB limit) and ~/cerastes-lanes/m4.8-check. Here: worktree
D/wt (detached at c7c45aa791, in `git worktree list`), an empty slice cerastes-m48check.slice. No process of mine runs.
Counsel calls: none.
