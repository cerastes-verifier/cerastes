# edg-backend-b report 4 (S13 session 1): the full check is prepared, nothing started (to 16:47Z, 2026-12-24)

**Script: `S/tools/fullcheck.sh`** (shellcheck and `bash -n` clean). **Not run:** none of its modes has touched the box. [R] = read or run this session.

## Use
- `fullcheck.sh <hash>` (a hash only; `HEAD` and branch names are refused). `JOBS` 24, `MEM` 100g, `BUILD_JOBS` 48.
  Looks first (load, memory, `docker ps`; stops if our container exists or another `*-check` container runs, unless `ALONGSIDE=1`); clones `~/cerastes-s13` from `~/cerastes-m4.7/base` (read only, also the submodules'
  `--reference`, dissociated); ships a bundle; checks HEAD, pins and a clean tree; starts `cerastes-s13-check` (`--init`, `cerastes-e1d:26.04`); runs the FULL `bootstrap.sh` (a fresh lane has no tools), then
  `CERASTES_LONG=1 scripts/check.sh` with stage times; after 45 s it verifies the container and the process run.
- `status`, `fetch` (logs and `summary.txt` to `S/full-check/`), `clean` (container, lane, the local ref; zombies; run `fetch` first).

## The box at 16:44Z, read only [R]
- 172 threads, load 46 / 49 / 33; 237 GB available; 383 GB disk free.
- **No cerastes check runs, and no cerastes process.** Others' containers: a drone job, `runner`, `cir-config-m67c-...` (another project), `cerastes-vlibc-shim`, `-ref`, `fedora` (2 weeks up). M4.7's lane is at `ade5b775`, which is an ancestor of `s13`.
  M4.7's session 7 may start its check later: the script's first look catches a container named `*-check`.

## Time
The last full check there took 2 h 17 min at 24 jobs (M4.7 session 6, [R] handoff §1). Ours adds a fresh lane's full bootstrap, which I have no measured time for.
