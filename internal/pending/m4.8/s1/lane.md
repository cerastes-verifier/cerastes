# The clang4 lane of M4.8 session 1 (ready 2026-12-30 01:20Z)

- Host: `ssh matt@clang4.cpp.al` (key ~/.ssh/id_rsa; its clock is UTC+1: use `date -u`). Shared with others' CI and the S19, S20, S21 lanes
  (`s19-lane` etc.): look at `uptime` and `free -g` first; never touch another lane, container or tree. Our jobs: 4 from 05:00 to 21:00 UTC, more at
  night by load (the whole host's day cap is 24 jobs for all of us).
- Lane folder: `~/cerastes-lanes/m4.8` = `/work/cerastes` in the container. Container: `cerastes-m4.8` (image cerastes-e1d:26.04, `--init`, 40 GB;
  `docker inspect -f '{{.HostConfig.Init}}' cerastes-m4.8` = true). Git clone at detached 1a51161637 (base code), fully bootstrapped in `build/`.
- Frozen base binaries: `/work/cerastes/frozen/base/{cerastes,cerastes-fe,cerastes-vir-selftest}` (never rebuild over them).

## Run programs in both modes
1. `ssh matt@clang4.cpp.al 'mkdir -p ~/cerastes-lanes/m4.8/runs/<name>/p'`, then copy the programs (and local headers) there:
   `scp -q *.c *.h matt@clang4.cpp.al:cerastes-lanes/m4.8/runs/<name>/p/` (for many files, `tar c . | ssh ... 'tar x -C ...'`: scp is slow per file).
2. `ssh matt@clang4.cpp.al 'docker exec -d cerastes-m4.8 bash -c "bash /work/cerastes/tools/lane_run.sh /work/cerastes/runs/<name>/p /work/cerastes/runs/<name>/out <jobs=4> \"c23 c++20\" <limit=300> [binary] > /work/cerastes/runs/<name>/log 2>&1"'`
   (without `-d` if it takes under four minutes). It runs every `*.c` of `p` in every mode and skips finished runs (safe to restart).
   `SIL=1 bash .../lane_run.sh` also reruns Silicon on the .vpr of every exit 1 or 3 (the Viper line of each failed row, `.sil`).
3. Outputs: `runs/<name>/out/<program>.<mode>.{out,err,exit,secs,vpr,vpr.map[,sil]}`; `log` has one line per run and `LANE-DONE` at the end.
   exit 124 or 137 = limit or memory: NOT MEASURED, never an outcome.
4. Failed rows with method and category: `python3 ~/cerastes-lanes/m4.8/tools/t0_table.py ~/cerastes-lanes/m4.8/runs/<name>/out` (needs SIL=1).

## Our own binary (a later code change)
Do not change the clone's HEAD under a running batch. To build changed sources: copy the changed files over `/work/cerastes` (rsync or scp; a bundle
and `git checkout` for a commit, as `tools/`'s setup in S/lane_setup.sh does), then `docker exec cerastes-m4.8 bash -c "cd /work/cerastes && ninja -C build/cmake cerastes"`
and copy it to `frozen/<name>/`; pass it as lane_run.sh's 6th argument. edg-backend does this on request.

The mutation run's lane is separate (test-mutator-M, its own container, mutation_box_run.sh).
