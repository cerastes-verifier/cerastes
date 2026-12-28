# edg-backend-check, briefing: this session's full check, in parts

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1), then: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library show main:internal/pending/s18/s2/briefings/edg-backend-check.md` and the scripts beside it on main (internal/pending/s18/s2/check/), reports
1 to 4 of the same agent (the last joint check: green in nine parts in 3 h 10 min, on this workstation and clang4), the head of scripts/check.sh and check_parts.py, and the notes check-sh-in-parts-pitfalls.md,
test-machines.md, fastest-full-check.md in /home/matt/.claude/projects/-home-matt-Documents-cerastes-cerastes/memory/. **You edit no repository file.**
**What:** `check.sh` in parts (static, long, tests-K-of-7; CERASTES_CHECK_KEEP_GOING=1; CERASTES_LONG=1 for long), every stage and test once, on the last commit of this session. The hash comes later
(expected 11:15Z to 12:30Z). **Now: prepare only, start no part.**
**Lanes.** clang4 (matt@clang4.cpp.al): look at its load first; a lane of our own ~/cerastes-cxxlib with a container cxxlib-check (`docker run --init`, 160 GB, 24 jobs; the recipe of S18's
box.sh), never another's lane or container; the row needs libstdc++ and g++ there: scripts/bootstrap.sh of this branch makes a table of libraries, so the container must have libstdc++-16-dev (and -15, as here, if it can be
had) beside libc++-21-dev. This workstation: a checkout of our own with a real build (submodules as checkouts, not links: the self-tests of bootstrap refuse a linked one, and doc/node_modules is needed), slice
cerastes-cxxlib.slice 24 GB, at most 8 jobs while S15's session lives (uptime, pgrep -c java). **Not the old computer** (it reset itself again last night).
**Two pins to carry:** the EDG pin is on GitHub. vlibc's new commit is not pushed: it will stand on main of /home/matt/Documents/cerastes/vlibc; both lanes get it by a bundle and the remote `local`
(scripts/vlibc_tree.py: refs/remotes/local/main; "NOT YET PUSHED" is a warning, not a failure).
Prepare with Commit 1 (076022acda) as a stand-in: clone or bundle, bootstrap, one small test file in both modes on each lane. Then hand back (at most 20 lines): what stands, the measured rate, your split
and its time. I resume you with the hash. Anything red later: stop starting parts and tell me at once. Cleanup only at my word.
State S/edg-backend-check-state.md, reports S/edg-backend-check-report-<k>.md.
