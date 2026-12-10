# edg-backend report 1 (M4.5f3 session 1): the build and the baseline are in; `src/` is open

Outcome: **bootstrap exit 0, baseline complete, every tool exit 0, nothing missing.** Written 2026-12-10 ~18:00 UTC. Base commit `fff1fa2f`;
the worktree's `src/` untouched (git status shows only `doc/modules/ROOT/pages/annotations.adoc`, `memory.adoc` and
`internal/notes/m8.md` modified, which are not mine).

## Build
- Submodules: `git submodule update --init --reference <main checkout's third_party/NAME>` for edg, vlibc, silicon, then silver inside silicon. [R]
  `git submodule status --recursive`: no `+`/`-`: edg `f0ed5525af`, silicon `6b540aa45e`, silver `f02e7010`, vlibc `1636715f`.
- `scripts/bootstrap.sh`: exit 0, 17:43:52 to 17:46:03 UTC (2 min 11 s; log `build/m4.5f3/s1/edg-backend/bootstrap.log`). [R]
- `build/env.sh`, `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` exist; `CERASTES_ROOT` is this worktree;
  `CERASTES_EDG_KIND=upstream` (the submodule pin); clang-21 builds, gcc-16 and clang-21 are the native compilers. [R]
- Binary sha256 (first 12): cerastes `9ac6aed11304`, cerastes-fe `c9434ec17fed`, cerastes-vir-selftest `6cf04cca0db4`.

## Baseline (`build/m4.5f3/s1/base/`), all run from the worktree root after `. build/env.sh`
| What | Command | Exit | Counts | Time |
|---|---|---|---|---|
| `bin/` | `cp -p` of the three binaries; `bin/cerastes-fe.sh` (written by me: `scripts/cerastes-fe.sh` without the pin check, running `bin/cerastes-fe`; shellcheck clean) | | sha identical to `build/` | |
| `vpr/` | `python3 scripts/regen_vpr.py --out build/m4.5f3/s1/base/vpr --cerastes build/m4.5f3/s1/base/bin/cerastes -j 8` | 0 | files expected 9974, written 9974, missing 0 (9974 `.vpr`, 9974 `.map`, `MANIFEST`) | 54 s |
| `selftest/` | `build/m4.5f3/s1/base/bin/cerastes-vir-selftest build/m4.5f3/s1/base/selftest` | 0 | 4332 lowering cases, 1040 rejection cases, 0 problems; 8664 files | 14 s |
| `rejections.txt` | `python3 scripts/rejections.py build/m4.5f3/s1/base/rejections.txt --bin-dir build/m4.5f3/s1/base/bin -j 8` | 0 | 3399 runs, 5338 lines (scalar/negative 1038 runs, memory/negative 2019, vlibc/negative 76, annotations frontend-error 266; two macos-only tests and two warnings tests "not run") | 27 s |
| `rej-out/` | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s1/base/rej-out build/m4.5f3/s1/base/bin -j 6` | 0 | 3399 files, every run exit 2 | 28 s |
Logs: `regen.log`, `selftest.log`, `rejections.log`, `rej-out.log` beside them. Total 792 MB.

**A caution for later comparisons [R]:** the frozen `cerastes` has the include directory compiled in (`strings` finds
`.../worktrees/m4.5f3/include`), and `bin/cerastes-fe.sh` takes `CERASTES_INCLUDE_DIR` from `build/env.sh`. A re-run of the frozen
base binaries after `include/cerastes.h` changes therefore reads the NEW header (Part A edits it). The raw outputs in `rej-out/`
and the `.vpr` tree were produced before any edit; do not regenerate them from `bin/` after the header changes.

## P91 (b), started while the bootstrap compiled (full report is report 2)
Files in `build/m4.5f3/s1/p91/` (`cand_b.h` = the planning's draft with `__typeof__(sizeof 0)` and `CERASTES_LEMMA(...)`/`CERASTES_GHOST(...)`
of `ghost_final.c`; `seq_native.c` = `cand_b.c` with the new lemma form; `ghost_final.c` includes `cand_b.h`; `ops_all.c`; `bad/*.c` 22 files;
`native.sh`, `nb.sh`, `link.sh`). Command: `<cc> -x c|c++ -std=c23|c++20 -Wall -Wextra -Wpedantic -Werror -U__CERASTES__ -I include -I . -c`.
- Correct code: `seq_native.c`, `ghost_final.c`, `ops_all.c` silent in gcc-16 and clang-21, C23 and C++20 (12 of 12 runs rc=0, `native-good.txt`);
  `seq_native.c` and `ghost_final.c` also compile at `-O0` and `-O2`, link with a `main` and run (16 of 16, `link-good.txt`). [R]
  No change to the draft header was needed beyond the two fixes.
- Mistyped operands (`native-bad.txt`, 22 files x 4 configurations): refused natively by all four: `_len` of an integer (int-to-pointer-cast),
  `==` and `?:` of two element types, `a + b`, `a[0]`, `*a`, a sequence to int, a pointer to a sequence, `_at` of a non-sequence;
  refused only by gcc in C (pedantic, object pointer <-> function pointer): `_len` of a pointer, `_concat` of two pointers.
  **Accepted natively by all four (the `...` operands): `_concat` of `cerastes_seq(long)` and `cerastes_seq(int)`, `_concat(a, int)`,
  `_at(a, seq)`, `_take(a, seq)`, `_drop(a, ptr)`, `_of(int, ptr)`, `_of(int, seq)`, `cerastes_seq(int *)` and `_of(int *, p)`, and calling a sequence.**
  So the reader must refuse those (record item 2 says so); more in report 2.

## State
Nothing of mine is running (no `java`, `z3`, `cerastes`, tool or waiter). Next: P91 (a) with `--il_display`, (c), then report 2; `build/m4.5f3/s1/edg-backend-state.md` is current.
