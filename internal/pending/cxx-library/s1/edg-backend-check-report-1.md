Outcome: both lanes stand at Commit 1 (076022acda), idle. No part started. All smoke and sample runs passed.
- clang4: ~/cerastes-cxxlib/base, container cxxlib-check (--init, 160 GB), full bootstrap exit 0; workstation: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/check-wt, build exit 0.
- Both list libc++, libstdc++, libstdc++-15, libstdc++-16. Smoke abs_value.c, c23 and c++20: 10 passed on each. The container has no g++-15.
- Rate (slice 1 of 64, 710 results, 0 failed on each): clang4 24 jobs 142 s (300/min, idle); here 6 jobs 408 s (104/min, load 20-37).
- Not exercised: check.sh's new shim_fingerprint --all and its self-test (not in Commit 1); the bundle of an unpushed vlibc commit; a real part.
- Split: clang4 24 jobs (box cap by day): static first, long, tests 7,6,5,4 of 7. Here, 8 jobs: tests 1,2,3. Whoever is free takes over.
- Estimate, not measured: clang4 static 30 min, long 45, a part 30; here a part 70. About 3 h 30 after the hash, plus 10 min update.
- Need: the hash. While my parts run here, no other prover run in cerastes-cxxlib.slice (24 GB, 8 jobs need all of it); else tell me.
- Left running: only the sleeping container. Scripts: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/box.sh, local.sh; state /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check-state.md. Counsel calls: none.
