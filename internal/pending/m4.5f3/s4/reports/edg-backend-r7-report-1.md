# edg-backend-r7 report 1 (M4.5f3 session 4, Task 1: the baseline)

Written 2026-12-14 about 13:20 UTC. Nothing of mine is running. Going straight on to Task 2.

**Outcome: baseline done, with one deviation from the briefing: the binaries' sha256 are NOT the briefing's.** The "no-op build" was not a no-op:
`flock build/m4.5f3/build.lock cmake --build build/cmake` rebuilt 19 steps (ninja prints "premature end of file; recovering": its log/deps
files are damaged, so every invocation recompiles about 19 objects and relinks). The old binaries (`4372e6a574f4…`, `4f6a025dbb6a…`) were
overwritten before I could copy them [R]. `git diff --stat c861c6dd HEAD -- src include CMakeLists.txt third_party` is empty [R], so the new binaries are
the same source; their hashes (`016a26263579…`, `086df47fa0f7…`, `39e12425c9b4…`) are stable across two further rebuilds [R]. Nothing contradicts
behavioural identity (regen 10403 files as in session 3, rejections 0 mismatches, attack.py 0 fail, walk and sweep counts as in session 3, 46 flagged
as in round 6) but I could not byte-compare against g7. The orchestrator may want to know the damaged ninja log costs a 19-step rebuild per build.

## Frozen base [R]
`build/m4.5f3/s4/frozen/base/` (SHA256 file beside): cerastes `016a2626357946977feb36133615fc9079a0572702d31c68e483dc6ea37cf7a1`,
cerastes-fe `086df47fa0f74d4f6301bd9f40db36dee4259b401d642a495ed7bc6ca99478cb`, cerastes-vir-selftest
`39e12425c9b4bf148f540388e5d97e0178eae3e546c4a380864cc4d165afbde9`, plus `cerastes-fe.sh` (the wrapper `rejections.py --bin-dir` and the tools need;
`scripts/cerastes-fe.sh` without the pin check, execs the cerastes-fe beside it; shellcheck clean). They read the live `include/cerastes.h`.

## Baseline outputs `build/m4.5f3/s4/base/` [R]
| What | Command (worktree root, `. build/env.sh`) | Result | Time |
|---|---|---|---|
| `vpr/` | `scripts/regen_vpr.py --out build/m4.5f3/s4/base/vpr -j 6 --cerastes build/m4.5f3/s4/frozen/base/cerastes` | 10403 expected, 10403 written, 0 missing | 84 s |
| `selftest/` | `frozen/base/cerastes-vir-selftest base/selftest` | 4410 lowering, 1114 rejection, 0 problems | 12 s |
| `rejections.txt` | `scripts/rejections.py base/rejections.txt --bin-dir frozen/base -j 6` | 3659 runs, 5712 lines (scalar/negative 1038/1090, memory/negative 2045/3911, vlibc/negative 76/79, annotations/negative 218/334, annotations frontend-error 282/298), 0 MISMATCH | 35 s |
| `rej-out/` | `internal/pending/m4.5f5/s4/tools/rejtexts.py base/rej-out frozen/base -j 6` (the briefing's path `s3/tools/pp/fuzz/rejtexts.py` does not exist; this is the tool) | 3659 files, every run exit 2 | 36 s |
| `walk/walk.json` | `cmpwalk.py capture frozen/base base/walk -j 6` | 7338 files; exits 0 x 6794, 2 x 478, 4 x 66 | 65 s |
| `fe_sweep.json` | `edg-backend-r7/tools/fe_diff7.py capture frozen/base base/fe_sweep.json 6` (new tool, from fe_diff6.py: records exit, sha256, flag per run instead of comparing two builds) | part 1: 484 front-end-only runs; part 2: 13884 walk-mode runs; 46 flagged (tag, #1665 or incomplete scan), as round 6's 46 | 127 s |
| `attack.txt` | `ATTACK_D=… ATTACK_FE=frozen/base/cerastes-fe.sh python3 edg-backend-r7/tools/attack.py` | 242 case-runs (135 cases x modes), **failures: 0** | 20 s |

Fuzzer smoke on the base: `fuzz_names.py 1 20` 0 misses, 33 live programs.

## Tools copied to `build/m4.5f3/s4/edg-backend-r7/tools/` [R]
`attack.py` (now reads `ATTACK_FE`, `ATTACK_D`; default the live `scripts/cerastes-fe.sh` and `edg-backend-r7/attack`), `fuzz/` (`fuzz_names.py` reads `FUZZ_FE`, `FUZZ_D`),
`fe_diff6.py` (unused), `fe_diff7.py`, `cmpwalk.py`. Not run: `scripts/check.sh`, `run_tests.py`, Silicon (regen used the hook).
