# edg-backend-c report 3 (S13 session 1): the full check is running (times UTC 2026-12-24)

- **Started** with `S/tools/fullcheck.sh 3cc26a41f6ba79de345668b1a86426ab8dae163e` at 19:02:54Z; the script exited 0 (log: `S/full-check/start.log`). No other check ran there (the guard passed) [R].
- **Container** `cerastes-s13-check` on clang4: running, `--init` true, 100 GB, not OOM-killed; `JOBS` 24 (outside 21:00 to 05:00 UTC), bootstrap clean [R].
- **Lane** `~/cerastes-s13`: HEAD `3cc26a41f6ba79de345668b1a86426ab8dae163e`, clean [R].
- **`check.sh` began** at 19:06:20Z. At 19:08:01Z: edg tree, vlibc tree, build, lint and edg configuration done; in the harness self-test; no FAIL line [R].
- **Load** 45.5 / 30.3 / 34.5; 226 GB available; `cerastes-s17` stands there (not touched); others' `cir` containers build [R].
- **Expected end** about 21:30Z (M4.7's last check: 2 h 17 min at 24 jobs) [I]; slower if others' load grows.
- **Watch:** `S/tools/fullcheck.sh status`; then `fetch` (to `S/full-check/`), then `clean` (container, lane `~/cerastes-s13`).
- Known flake (from the orchestrator): `test_run_tests.NothingLeftBehindTests` fell once by timing in M4.7's run today.
