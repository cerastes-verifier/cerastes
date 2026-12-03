# edg-backend report 16 (Task 12), 2026-12-02 ~23:40 UTC

## (1) The full check's container
Checked first: `docker ps -a` on the box showed no `cerastes-fullcheck-*` (the removed `cerastes-s8-ubuntu-26.04` is gone; `cerastes-s8-ubuntu-24.04` and `-c20` still exist and were not touched). The lanes' own recipe (scripts/box_lane.sh `setup`, line 205, and handoff §6): `docker run -d --init --name <n> -v <dir>:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=<n> <image> sleep infinity`; `docker inspect cerastes-e1e2-work` shows no other flag (Init true, Cmd sleep infinity, Env CERASTES_JOBS, CERASTES_CI_PROFILE, PATH, DEBIAN_FRONTEND, JAVA_HOME_17_X64 from the image).
Ran: `docker run -d --init --name cerastes-fullcheck-ubuntu-26.04 -v $HOME/cerastes-s8/p-ubuntu-26.04:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=32 cerastes-e1d:26.04 sleep infinity` -> container 424de638fa16, "Up".
Smoke (in the container, /work/cerastes; the directory holds 09f4922d6 "snapshot e1e2f-j4q (not a session commit)"):
- `git status --short | wc -l`: **64**, every line an untracked old check log or marker (`check-e1e2-run1-b9e1ab9.log`, `check.log`, `check.exit`, `d2b2a-build.log`, ...), no modified or staged tracked file; unchanged after the bootstrap. (They are old; the orchestrator's ship will do `checkout -f` and leave them; say if they should be removed first, which I did not do.)
- `CERASTES_BUILD_JOBS=8 scripts/bootstrap.sh --build-only`: rc 0, **4 s** (everything already built: silicon.jar, node v22.22.1, antora 3.2.3 reported present).
- `build/cerastes verify tests/scalar/abs_value.c`: "verified (1 function; ...)", rc 0, **5 s**.
Nothing shipped there. The container uses 32 jobs only when check.sh runs (CERASTES_JOBS=32 baked in, as for the lanes); I used 8 for the smoke.

## (2) scripts/check.sh
`VIR_CASES_MIN=3644` -> `3725` (line 106; the only 3644 in scripts/ or src/; e2-jb2's self-test: 3725 lowering cases, 640 rejection cases, 0 problems). `shellcheck scripts/check.sh`: clean. Diff: 1 line. Worktree file, not committed.
