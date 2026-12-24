# edg-fork-m, report 1 (2026-12-24 04:34Z): the merge, the builds, the measure's plan

## Outcome
- **Merge: `cerastes-m5b` = `c0ad499c4408f310bddd4039cc43526ba46f5b54`** (parents `707518db46`, `6c9d69db9f`). No conflict. Not pushed; `cerastes` not moved. No trailer.
- **All builds succeed: native stock here, and on the box the 32-bit preset and all four new presets.** No test was run.
- **All five other configuration pairs are measurable** (by build and by reading the harness; no test run yet, so not proven).
- Nothing of ours runs on the box; it is free for the 05:30Z check.

## Merge [R]
- `git diff --stat HEAD^1 HEAD`: `src/Changes` (+14) and `src/pending_changes/gh-741-thread-local-member-variable-template.txt` (deleted: upstream's own note, collected into `Changes`). The patch equals `git diff 5f9fcbce53 edgcpp/main`. The fork's pending notes are unchanged. No source file under `src/` changed otherwise.

## Builds [R]
- Local: `edgbuild.sh m5b-fork m/stock`, exit 0, 0 `warning:` lines. Copied to `$S/m/base-bin` (the lanes' parent; same sources as `707518db46`).
- Box: bundle `edg-suites/m5b-s3.bundle`, tree checked out at `c0ad499c44`, clean (first restored three tracked files deleted in the tree's working copy, `.tmp/.gitignore`, `.tmp/README.md`, `tests/runs/.gitignore`). Images not pulled.
- Runner: `edg-suites/run2.sh` (copy of `run.sh`, which is kept; also `$S/m/run.sh`): third argument `64|32|macos-like|windows-like|variants|legacy`, filter `-` = build only. `builds.sh` ran the five builds with `-j 48`, 04:30:31Z to 04:31:47Z, all `BUILD OK`.
- `warning:` lines: 32-bit 0; macos-like 128; windows-like 440; variants 148; legacy 456. **None is on a line the fork changed** (`git blame` of each against `edgcpp/main`). 432 each of windows-like and legacy are cpfe's "incompatible redefinition" at `lib_src/config.h` 265 while building the runtime library (upstream's file).
- `shellcheck` on `run2.sh`: the quoting and `cd` notes it also gives for the original `run.sh`; not fixed.

## The configurations [R: tests/.edgy/config.json, dev_tools/bin/edgy, ci-toolchain.yml, edg-docker-test]
Upstream added `edg_macos_like`, `edg_windows_like`, `edg_variants`, `edg_legacy`, each with `_cp`. Each pair has a preset `linux-gcc-<name>-debug`, build directory `build/gcc-<name>`, `EDG_BASE` = `dev-env/gcc`, as in CI. Nothing needed beyond the names.

| configuration | executable | expectation chain (nearest first) | measurable |
|---|---|---|---|
| `edg_x86_32` | `cpfe` | 32 -> `edg_x86_64` | yes |
| `edg_x86_32_cp` | `cpfe-cp` generating back end (`cpfe` for C) | 32_cp -> `edg_x86_64_cp` -> `edg_x86_64` | yes |
| `edg_{macos_like,windows_like,variants,legacy}` | `cpfe` | X -> `edg_x86_64` | yes |
| `edg_{...}_cp` | as `_cp` | X_cp -> `edg_x86_64_cp` -> `edg_x86_64` | yes |

- `cmp_run.py` reads `default_config` and `inheritance` from the run's commit, which gives these chains. To check against `edgy`'s own `+/-` lines on the measure run.
- Recordings: the fork's `GH-*` tests have `default` recordings and 16 `edg_x86_64_cp` overrides only; the single `edg_{macos,windows,variants,legacy}_cp` GH overrides are upstream-style. So an output that differs by configuration will show as a mismatch.

## The measure's plan (after Run T)
`run2.sh M-<v> <tip> <v> <jobs> changes/GH` for `32`, `macos-like`, `windows-like`, `variants`, `legacy`; expected entries restricted to `GH-*` (else the unrun tests read as vanished); counted per configuration and kind from the runtime archives. **Every `fn` case whose outcome differs (a refusal that does not fire) is reported at once.** Time: about 10 minutes of machine, about 40 minutes of mine for the classification.

## Run T
`run.sh T3 <tip> 64 <jobs> changes,regressions,imported,edg,cwg,stdlib`: about 15 minutes of machine, about 20 for the comparisons. It cannot run beside the other session's check (from 05:30Z to 06:00Z); if the tip is not assembled by about 05:10Z, it waits for that check to end.
