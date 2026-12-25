# S14 session 2: the full check on clang4 (prepared 2026-12-25 15:40Z; nothing created or started there)

Script: `S/tools/boxcheck.sh` (S = `W/build/s14/s2`). `bash -n` and shellcheck clean; only `look` has been run.
Subcommands: `look`, `prep [ref]`, `run [ref] [jobs] [memory]`, `status`, `fetch`, `clean`. `ref` defaults to `refs/heads/s14`.

## The machine at the look
| time (UTC) | load 1/5/15 | cores | RAM available | disk free | zombies (ours) |
|---|---|---|---|---|---|
| 15:36:21 | 18.8 / 20.8 / 31.2 | 172 | 233 of 251 GB | 364 GB | 1 (0) |
| 15:38:46 | 25.6 / 23.4 / 30.7 | 172 | 233 of 251 GB | 362 GB | 0 (0) |

Boot id `a1d25e47-b727-4e08-a4fd-f8f139dd22b0`, up 21 days. Containers, none ours: two or three `ghcr.io/edgcpp/cir-env` (others' work, changing by the minute), `runner`,
`cerastes-vlibc-shim`, `cerastes-vlibc-shim-ref`, `fedora`. Lanes present: `~/cerastes-e1e2`, `~/cerastes-m4.5d1`, `~/cerastes-s8`, `~/cerastes-vlibc-shim`; no `~/cerastes-s14`.
Image `cerastes-e1d:26.04` is there; its user `runner` is uid 1009, the host's `matt`, so the lane's files are ours to remove.

## Job count
**24 jobs, `--memory 100g`** (the script's defaults). Outside 21:00 to 05:00 UTC the cap is 24. The last all-green full check there at 24 jobs took 2 h 37 min
(2026-12-24, `8680fa92`, 38,761 tests). At 48 jobs and 160g (M4.7, `e7c38b43`, 2026-12-25) the tests ended in about 76 min, but one test was lost to the 300 s limit at a load near 180,
which stops `check.sh` and leaves the later stages to a script. If the start falls between 21:00 and 05:00 UTC and the load is low, `run s14 48 160g` is allowed; I would still take 24
unless the time matters. Expect about 3 h plus the first bootstrap of a new lane (inferred, not measured).

## The lane and the bundle
- Lane `~/cerastes-s14/base`, our own: `git clone https://github.com/cerastes-verifier/cerastes` (public; `git ls-remote` works from the box without credentials).
- The commit need not be pushed: `git -C W bundle create S/box/s14.bundle ^refs/remotes/origin/main refs/heads/s14`, `scp`, fetch into the lane, `checkout --detach <hash>`.
  It writes no ref and nothing else into W's git. If `origin/main` already holds the commit, no bundle is made.
- It takes a committed branch tip only. Commit first; a joined tree needs a branch name, passed as `ref` to `prep` and `run`.
- Submodules: the pins at HEAD are all on a remote branch today (EDG `c8a18a5c47` on the fork's `cerastes`, silicon `6b540aa45e`, vlibc `3e4d20f8fe`), so the lane takes them from GitHub.
  A pin that no remote branch holds goes over in a bundle of its own (`bundle create .. HEAD --not --remotes`; this path is written, not exercised). The nested `silver` has no such path.
- `prep` ends only if HEAD is the hash, the tree is clean and no submodule shows `-`, `+` or `U`.

## The container and the commands
```
S/tools/boxcheck.sh look
S/tools/boxcheck.sh prep            # after the last commit
S/tools/boxcheck.sh run             # or: run s14 48 160g
S/tools/boxcheck.sh status          # as often as wanted; read only
S/tools/boxcheck.sh fetch
S/tools/boxcheck.sh clean
```
`run` does: `docker run -d --init --memory 100g --name s14-check -v ~/cerastes-s14/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity`,
checks `HostConfig.Init`, then `docker exec -d` of `scripts/bootstrap.sh` (a FULL bootstrap: a new lane has no tools, and `--build-only` would stop) and `CERASTES_LONG=1 scripts/check.sh`,
stage lines time-stamped. No waiter stays on this machine.

## What to look at
- `status`: the lane's HEAD; the boot id at the start against now (a reset voids the run); `s14-check` running, its init, `oom-killed`; the stage lines; PASS and FAIL counts and the FAIL blocks.
- The end: `build/s14-check.exit` (the exit code, then the time) is 0, and the log holds `check.sh: all green` and `check.sh: long tier: ran (CERASTES_LONG=1)`.
- A test lost to 300 s is run alone before anything is concluded (the plan). `check.sh` stops at a red stage: the later stages then have not run.

## Results and cleanup
- `fetch` copies `s14-boot.log`, `s14-check.log`, `s14-check.exit`, `s14-boot-id`, `s14-start` to `S/box/`.
- `clean` (after `fetch`, on your word): removes `s14-check` (only if it mounts our lane), then `~/cerastes-s14` whole and the local bundle; prints what is left, zombies and `df`.
  The image stays. No other container, lane or process is touched.
- Joint check: the owner's rule is one check for sessions that end the same day; S15 is live, so that is to be proposed before `run`.
