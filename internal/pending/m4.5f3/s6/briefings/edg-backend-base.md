# edg-backend (M4.5f3 session 6): the session's baseline

Read first: `build/m4.5f3/s6/briefings/common.md` (the rules for every agent; they bind you). **Your files:**
`src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`, `internal/il-inventory.md`.
**Machine share:** 6 concurrent verifier runs (`-j 6` / `--jobs 6`). Report `build/m4.5f3/s6/edg-backend-report-<k>.md`;
state `build/m4.5f3/s6/edg-backend-state.md`; scratch `build/m4.5f3/s6/edg-backend/`. **Never run `scripts/format.sh`**
without `--check` (format with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`).

## Task 1: the session's baseline (now, before any edit)

`build/` holds binaries built on 2026-12-14 (no `src/` change is known since `fe215dc8`, but check). Run `flock
build/m4.5f3/build.lock cmake --build build/cmake` first (session 4 and 5 saw ninja relink every time because its deps
log was damaged; compare the sha256 of the three binaries before and after and say whether they changed), then copy
`build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and the wrapper `cerastes-fe.sh` (as session 5
made it: `scripts/cerastes-fe.sh` without the pin check, ROOT fixed to this worktree, exec'ing the `cerastes-fe`
beside it) to `build/m4.5f3/s6/frozen/base/` with a `SHA256` file. Then into `build/m4.5f3/s6/base/`, exactly as
session 5's baseline did (`internal/pending/m4.5f3/s5/reports/edg-backend-report-1.md`, its table of commands; the
tools are `scripts/regen_vpr.py`, the VIR self-test binary, `scripts/rejections.py`,
`internal/pending/m4.5f5/s4/tools/rejtexts.py`, `internal/pending/m4.5f3/s4/tools/pp/cmpwalk.py capture`): `vpr/`,
`selftest/`, `rejections.txt` (0 MISMATCH expected), `rej-out/`, `walk/`. **When those five are written, create the
empty file `build/m4.5f3/s6/base/BASELINE-DONE`.** Write report 1 (counts against session 5's, times, sha256s) and
hand back. Stop every process you started. Then wait: the orchestrator sends your next task by message (either the
fix of the owner's question 1, or, after probe P92, Part X's reader).
