# edg-fork-m, report 1 (2026-12-23 19:05Z): the suites on the old computer (run J2), the local stock build

## Outcome
**The old computer gives the same results as clang4. Run T2 can be made there.** Run J2 (`088182e8b1`, six suites,
`edg_x86_64` and `edg_x86_64_cp`) has exactly run J's differences (6 and 5, the same tests and statuses), and its
outputs equal run J's in every case of every test. The local stock build at `088182e8b1` is done, 0 `warning:` lines.

## Run J2 [R]
- On `mborland@192.168.1.167`, `~/cerastes-lanes/m5b/edg-suites/`; 18:18Z to 19:03Z (about 45 minutes), 8 jobs
  (edg-box was building there), `--memory 20g`, `--init` (edg-exec's own), container `cerastes-edg-m5b-J2-134687`.
- `edgy` exit 0; commit `088182e8b140...`; `journalctl --list-boots` shows the same boot before and after.
- `cmp_run.py` (runs/J2/cmp.txt), 6 in x64: imported pr106188, lambda-04-templ-parm, pr115905; edg gnats/21769;
  cwg1835, cwg2881. 5 in x64_cp: the same without cwg1835. `edgy`'s own `+` lines in run.log: 11 = 6 + 5.
- `boxcmp.py runs-clang4/J/results runs/J2/results` (runs/J2/cmp-outputs.txt): 86117 archives in each, all paired;
  48994 cases (x64) and 48731 (x64_cp): **no test with a difference** in status or output files.
- `boxgh.py` (runs/J2/gh.txt), the baseline for T2's count: x64 181 GH tests, 1347 cases, all `PASS`; x64_cp 155
  tests, 1158 cases, 1156 `PASS` and the 2 recorded `FAIL` (GH-first-decl-ok, GH-first-decl-clang-ok).

## The place
- Image `ghcr.io/edgcpp/dev-env` by `docker pull` (public; digest `1c1cf78d322b...` = the pin in `edgdocker`).
- `tree`: a clone of the fork from GitHub; the tip comes by a bundle. `run.sh` is session 1's with two changes (root
  path, `--memory 20g`; local copy `m/box-scripts/run.old.sh`); `cmp_run.py`, `boxcmp.py`, `boxgh.py`, `shim/docker`
  are clang4's, unchanged. Run J's results are copied to `runs-clang4/J` (703 MB; clang4 was only read).

## Local
- `m/stock` (build at `088182e8b1`, `m5b-fork`), `m/base-bin` (copy of its `bin`, 9 files).

## Not run
No test here yet (items 1 to 3 wait for the commits). 32-bit configurations.

## Left
Nothing of mine is running, here or there; no container and no zombie on the old computer. Kept there: the lane
(tree, runs/J2, runs-clang4/J).
