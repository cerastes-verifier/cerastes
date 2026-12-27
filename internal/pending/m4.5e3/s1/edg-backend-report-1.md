# edg-backend report 1 (session 1, Step 0)

Base `104d615009` (W's HEAD, W's tracked tree clean at the hand-back). No edit of `src/`, no commit.

## 1. Submodules and bootstrap
- `submodule update --init --reference <superproject's module>` for the three; the checked-out commits are the
  superproject's pins: EDG `9a224d16f2`, Silicon `6b540aa45e`, vlibc `3d992b46b0`. Silicon's own `silver`
  submodule (`f02e701063`) was cloned from GitHub by the bootstrap.
- `scripts/bootstrap.sh`: exit 0, 2 min 43 s (`edg-backend/bootstrap.log`, `bootstrap.time`). From the network:
  sbt 2.0.10, silver, Z3 4.16.0, clang-format 23.1.3, `npm ci` in doc/ (node 22 warns that doc asks for 26).
  Whether sbt fetched Scala dependencies I did not check.

## 2. Tools (`S/tools/`, README there)
- The session before's (`internal/pending/s15/s2/tools/`) and the planning's four, re-pointed; `grep -i s15` over
  `S/tools` is empty. `memrun`: slice `cerastes-e3.slice`, 16 GB session, 10 GB a run. `boxcheck.sh`: lane
  `~/cerastes-e3`, container `e3-check`, 160g, default jobs 24 for `run` (was 48); not run.
- `mklive.sh`: an unused variable dropped. `baseline.sh` gained the two lints, `READY-regen`/`READY`, `SKIP_BUILD`.
- The watchdog runs (pid 2505325, 14 h from 04:01:54Z, only processes naming `worktrees/m4.5e3/`). It is left
  running for the session: kill it at the session's end.

## 3. Frozen base
`S/base-wt` (detached worktree), `S/frozen/base/` with SHA256SUMS; README written 04:05:36Z.

## 4. Baseline (`S/base/`, logs `S/base-logs/`)
| Step | Result | Time |
|---|---|---|
| VIR self-test | 5615 lowering cases, 1792 rejection cases, 0 problems (as expected) | 27 s |
| `regen_vpr.py -j 4` | 17738 expected, 17738 written, 0 missing; 17738 maps (`S/base/vpr`, 999 MB) | 1102 s, done 04:24:25Z (`READY-regen`) |
| self-test lint | 5615 files clean | 412 s |
| corpus lint (1 job) | RUNNING | |
| `rejections.py -j 1` | RUNNING: 6720 runs; about 825 in the first 3 or 4 minutes | |
| `rejtexts.py -j 1` (`S/base/rej-out`) | after rejections (a second pass of the same runs) | |

**To see the end:** `S/base/READY` exists (written last); `S/base/steps.txt` then holds `vlint`, `rejections`,
`rejtexts` with rc and seconds, and `ALL`. Check every rc is 0, and `tail -1 S/base-logs/vlint.log`. The runner is
`edg-backend/rest.sh` (pid 3082747), detached with setsid so it outlives this agent. Rough estimate, not measured:
all done between 05:45Z and 06:00Z.

**One slip:** to start the rejections beside the corpus lint I sent SIGSTOP to `baseline.sh`; the harness ended
the whole job, lint included. About 21 minutes of the corpus lint were lost; `rest.sh` started it again from zero.
The complete steps before it are unaffected.

## 5. T-A for encode.cpp: `S/t-a-encode.md`
- Within the T-A table. Survey descriptions hold at today's lines.
- Reader of the arguments the surveys do not name: `forall_parameters` (16185); not a class-key reader.
- Class walkers for Part K: only three have a pattern to edit (`forall_classes_in` 28681, `forall_class_order`
  29130, `forall_widened_read` 29162); `multi_class_why` and `later_class_arithmetic` follow from them. The
  encoder's walkers need no leaf path (limits are between slot classes), only to see through `MemberAddr`; inert
  in Commit 1.
- F2: the encoder ACCEPTS a single read `X.a[1]` for every root probed, in every mode probed (table in §5), a
  global structure's `gs.a` included; framing is the lowering's answer. No bound local is needed by the encoder.
- `gs.a` (global or static storage) as a `pure` application's argument is folded to an address constant; as a
  quantifier's argument it is not. Both refused today.

## 6. Trial merges: `S/trial-merges.md`
Conflicts only in documents and at append points (`scripts/check.sh` floors and `selftest.cpp` includes, with
`m4.5e1f`); none inside a function body of §1. `m4.5e1f`'s uncommitted diff: `lower.cpp` in `struct Fn`,
`is_element_site` (new code after it), `call_atoms`, `stmt`, `function`; none in §1's column; no change to
`encode.cpp`, `check.cpp`, `vir.cpp`. It edits `lint_mutate.py`'s `CLASSES` at line 388, next to where this row's
classes go (line 389): expect a conflict there.

## What else ran
Encoder-only probes (`--cerastes_verify_selftest=silicon_timeout`, no Silicon) with the live and frozen
binaries, about 150 small files in `edg-backend/probes/`, and one `--il_display`. They were NOT run through
`memrun` (no Silicon starts). No test runner, no Silicon run of mine. Counsel: 0 calls.
