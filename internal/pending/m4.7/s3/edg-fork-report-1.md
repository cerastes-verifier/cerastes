# edg-fork report 1 (M4.7 s3): the two 64-bit suites at 59c521cb6e on the box: only the pin's own differences

**Outcome: PASS, no STOP.** `edg_x86_64` 10 differences and `edg_x86_64_cp` 2, exactly the pin's known set; no other
test differs from the expectation files of `59c521cb6e`. [R]

## The run [R]
- Box `~/cerastes-edg-suites/` recreated: `tree` from a bundle of the clone (branches `cerastes-fntype` 59c521cb6e and
  `cerastes` f60b5cabed, full history), `runs/`, `shim/docker`, `run.sh`, `cmp_run.py` (from
  `internal/pending/m4.5f3/s2/tools/fork/box/`).
- `./run.sh fntype 59c521cb6e 64 24 changes,regressions,imported,edg,cwg,stdlib`: clean build, both 64-bit
  configurations, 24 jobs, `edgy` exit 0; started 15:13:10Z, done by 15:28:44Z; container `cerastes-edg-fntype-*` with
  `HostConfig.Init=true`. `commit.txt` = 59c521cb6edd5459e9cdb1dd5d96e1b28d4a80e3.
- `cmp_run.py tree 2026.12.22-16.13.32 <config> 59c521cb6e` (outputs `runs/fntype/cmp-<config>.txt`):
  - `edg_x86_64`: TOTAL 10: new `PASS--OUTPUT MISMATCH` `GH-postfunc`, `-c`, `-cls`, `-inherit`, `-inst`, `GH-reg`,
    `GH-result-name`, `-unnamed`, `cwg1835`; `cwg2881` ABORT -> ABORT--OUTPUT MISMATCH.
  - `edg_x86_64_cp`: TOTAL 2: `cwg1835`, `cwg2881`.
  - non-PASS actual/expected equal in regressions 2/2 (cp 5/5), imported 9103/9103 (9074/9074), edg 84/84 (238/238),
    stdlib 3/3 (3/3); changes 93/85 (the eight) (cp 165/165).
- `GH-typedef-fn*`: 11 test files executed in each configuration; none non-PASS in `edg_x86_64`; in `_cp` two
  `REQUIREMENTS NOT MET` (`GH-typedef-fn`, `-result`), as recorded.

## The ten mismatching tests are not masking a change [R] (extra, not in the briefing)
A known mismatch would hide a second change in the same test, so I ran those ten at the pin too
(`./run.sh pin10 f6ef17b29e 64 24 changes/GH-postfunc,changes/GH-reg,changes/GH-result-name,cwg/cwg1835,cwg/cwg2881`,
15:29 to 15:30Z, exit 0) and compared the result archives (`change.diff` and the observed `output.txt` files) of pin and
tip with `~/cerastes-edg-suites/diffcmp.py`: byte-identical for all 8 `GH-*` (edg_x86_64) and both `cwg` in both
configurations.
