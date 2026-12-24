# edg-fork-m-2, report 4 (2026-12-24 04:59Z): the suites' place on this workstation

## Outcome
The place works; Run T3 is started. (The assembly is report 5a.)
- `$S/m/edg-suites/`: `tree` (clone of the fork's clone, `--no-hardlinks`, 5.1 GB, at `26e955d4da`), `run.sh` (the box's
  `run2.sh` with the local root and `nice -n 10` inside the container), `shim/docker` (name `cerastes-edg-m5b-<label>-<pid>`,
  `--memory 24g`; `--rm` and `--init` are `edg-exec`'s own), `cmp_run.py`, `boxcmp.py`, `boxgh.py` (the box's, unchanged),
  `runs-clang4/J` (run J's suite logs and the archives of its failing cases) [R].
- Image `ghcr.io/edgcpp/dev-env@sha256:1c1cf78d322b...`, pulled by digest: clang4's digest [R: `docker images --digests` both].
  `docker system df` before: all zero (no image, no container). After: 1 image, 4.387 GB, no container [R].
- Test run P1: `changes/GH-spec-only-cleanup-set.sft.cpp`, both x86-64 configurations: build 0 `warning:` lines, `edgy` exit
  0, 6 cases `PASS--NO PREVIOUS OUTPUT` (it has no recordings yet) [R: `runs/P1`].
