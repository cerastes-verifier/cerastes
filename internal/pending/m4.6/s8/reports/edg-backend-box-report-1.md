# edg-backend-box report 1 (03:33Z): full check started, not finished

Outcome: the full check is RUNNING on clang4 at branch tip 1e4a48da; no result yet.

- [R] Bundle: git bundle create m4.6-s8.bundle f7524d0b..m4.6, scp'd to ~/cerastes-e1e2/m4.6-s8.bundle.
- [R] Lane ~/cerastes-e1e2/base: fetched to refs/tmp/m4.6-s8, detached; HEAD = 1e4a48da824634a058e380892f7249a7ae2430b5; git status clean; submodules f6ef17b29e (EDG), 6b540aa45e (Silicon), 3e4d20f8 (vlibc), no '+'.
- [R] Before: zombies 0 (ours 0); df ~ 874G, 484G used, 346G avail (59%); load 560/649/696 at 03:32Z (288 by 03:33Z); mem 251G total, 176G free; image cerastes-e1d:26.04 present. No old m46s7-*/s*-check.* logs existed in build/ (nothing removed).
- [R] Container: docker run -d --init --name m4.6-s8-check -v ~/cerastes-e1e2/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity; Init printed true.
- [R] Started 03:32:37Z: docker exec -d m4.6-s8-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s8-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s8-check.log 2>&1; echo $? > build/m46s8-check.exit". 20 s later the boot log was at "ninja -C build/cmake".
- Logs (on the box): ~/cerastes-e1e2/base/build/m46s8-boot.log, m46s8-check.log, m46s8-check.exit (exists only when done).
- Note [R]: the local worktree has uncommitted edits (internal/ notes, record 0075, questions.md); they are not in the bundle and do not affect the check (the check runs the committed tip).
- No waiter left running; no local processes started. State: build/m4.6/s8/edg-backend-box-state.md.
- Cleanup (step 6) not done; waiting for the orchestrator.
