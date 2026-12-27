# edg-backend, briefing 1 (Step 0): done; baseline green (2026-12-27 15:24Z)

[R] = read or run this session. S = $W/build/s18/s1.

- **Build** [R]: submodules at the pins (edg 9a224d16f2, silicon 6b540aa45e + silver f02e701, vlibc 3d992b4); `scripts/bootstrap.sh` rc=0 in 296 s (`S/edg-backend/bootstrap.log`).
- **Tools** [R]: `S/tools/` (README, READY): memrun (slice cerastes-s18.slice, 20 GB / 10 GB a run, no swap), watchdog, baseline, mkwt, mklive, proof, snap, sidecut, land, static-stages, cmpvpr (now normalizes checkout paths), rejtexts, cmp*; `boxcheck.sh` not copied. No s13/s14/s15 path left (two history comments).
- **Watchdog** [R]: pid 1638595, 50400 s from 14:25Z, log `S/tools/watchdog.log` (no kill so far). Its test, before it signals anything:
  `case "$(tr '\0' ' ' < /proc/$pid/cmdline)" in *"$W/"*) ours` else `case "$(readlink /proc/$pid/cwd)" in "$W"|"$W"/*) ours` else never touched. `--list` showed the s15 and m4.5e3 provers as "other".
- **Baseline** [R] `S/base/` (frozen `S/frozen/base`, README written), `steps.txt` all rc=0:
  VIR self-test 11,382 files (5691 lowering cases, 1796 rejection cases, 0 problems); regeneration 17,909 Viper files and 17,909 maps, 0 missing (25 of them vlibc source-fixture runs), 1162 s at 7 jobs;
  rejections 6720 runs, 9534 lines (1125 s); raw texts `S/base/rej-out` 6720 runs (924 s).
- **Smoke** [R]: `internal/pending/s18/planning/spikes/p1/a.c` and `b.c` are both `verified` on the base: the hole.
- **`-D` on `cerastes verify`** [R], both modes: `-D_GNU_SOURCE` and `-D_POSIX_C_SOURCE=200809L` are refused (`-D of _GNU_SOURCE is not supported: it is a reserved identifier ...`, exit 2); `-DNDEBUG` is accepted.
- **`config.h` with `#define _GNU_SOURCE`, included first, then `<limits.h>` and a user header** [R] (`S/edg-backend/facts/`):
  C23: accepted, `PATH_MAX` exists (without `config.h`: `error #20: identifier "PATH_MAX" is undefined`); the same `#define` at the top of the `.c` file is accepted too.
  C++20: refused, header or `.c` alike: `error #cerastes-annotation_macro_changed: the macro "_GNU_SOURCE" cannot be defined here` (the C++ mode predefines it, and `PATH_MAX` exists without it). C17 is no mode of cerastes.
  `#define _POSIX_C_SOURCE 200809L` in such a header: accepted in both modes.
