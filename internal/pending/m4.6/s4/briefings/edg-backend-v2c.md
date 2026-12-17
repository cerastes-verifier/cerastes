# edg-backend-v2c, M4.6 session 4: the baseline, then V2's last fix and its proofs (Commit 4)

Read first: `build/m4.6/s4/briefings/common.md`. Then: record 0075 item 15 with its "As designed" paragraph
(`internal/decisions/0075-chars-and-strings.md`, lines ~425-466); `internal/pending/m4.6/s3/part-v2-encoder.md` (V2's
design); `internal/pending/m4.6/s3/auditor-m2-report.md` **S1** (lines 84-100: the finding you fix);
`internal/pending/m4.6/s3/auditor-v2-report.md` §1 and §5; `build/m4.6/s4/from-s3/edg-backend-v2b-report-1.md` and
`edg-backend-m2-report-*.md` (who built V2 and its S1 fix, and how they proved it); session 1's baseline table
`internal/pending/m4.6/s1/edg-backend-report-2.md` (every baseline command). `internal/encoding.md` ~2160-2170 (V2's
text). **Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. Role name: `edg-backend-v2c`. **Machine share:** 8 for the baseline's regeneration and
rejection runs (no Silicon), then 2. `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`.

## 0. The baseline at the branch tip `879d402d` (first)

The worktree `$W` holds V2's uncommitted work, so the baseline is built elsewhere: a detached worktree
`build/m4.6/s4/base-wt` at `879d402d` (`git worktree add --detach`), `third_party/{edg,silicon,vlibc}` symlinked to
`$W`'s (vlibc at `3e4d20f`, the commit's gitlink), `build/edg` and `build/tools` symlinked to `$W`'s, its own
`build/cmake` configured and built the way session 3 built its audit worktrees (`internal/notes/process.md` ~203; the
`internal/pending/m4.6/s3/briefings/edg-backend-c3.md` recipe; `scripts/bootstrap.sh --build-only` if that is the
cleanest route; say which). Then into `build/m4.6/s4/base/`: `bin/` (the three binaries copied, a `cerastes-fe.sh`
pointing at them, a README with sha256 sums **written last**), `vpr/` (`regen_vpr.py`), `selftest/` (the VIR
self-test), `rejections.txt` (`rejections.py`), `rej-out/` (`internal/pending/m4.5f5/s4/tools/rejtexts.py`), with
logs. Compare the counts with session 3's at Commit 3 (`build/m4.6/s4/from-s3/` has no c3 report: use the orchestrator
state log `internal/pending/m4.6/s3/reports/orchestrator-state.md`, "edg-backend-c3 report-1": regen 11322; VIR self-test
4487 lowering, 1205 rejection; `cerastes --selftest` 264 at Commit 3's tree). Maps name the vlibc path: normalise as
session 3 did. Report the baseline (`edg-backend-v2c-report-1.md`) as soon as `base/bin/README` is written, then go on.

## 1. The fix: `byte_param_in_type` by positive identification

Record 0075 item 15 and `internal/encoding.md` say that in a byte-range definition's body a `void *` parameter named
anywhere other than its one conversion and a `return` is `byte_range` ("any other node kind ... counts as naming one:
fail closed"). `byte_param_in_expr` keeps that (`default: return true`); **`byte_param_in_type`
(`src/backend/encode.cpp` ~36948) does not**: its `default: return false` answers "not named" for every type kind but a
typeref, a pointer and an array, and it follows an array only through its element type. Re-read M2 named four bodies
that are accepted, each in the body of a `vlibc_` byte-range definition: `sizeof(int (*)(typeof(__s)))` (a function
type), `sizeof(char[sizeof(__s)])` (an array bound), a local declaration `char b[sizeof(__s)];`, and `typeof(__s) q;`
with `q` never read. Nothing unsound follows from them (an unevaluated operand reads nothing); the defect is that the
code is not the positive identification the text states. The rule to build:
- **Free** (no parameter can be named inside): only the type kinds that hold no other type and no expression, each
  named in the code (integer types including enumerations' underlying use, floating, `void`, `bool`, and whatever else
  you can show from `il_def.h` holds neither). **A function type** is walked fully: its result and every parameter
  type. **An array** is walked through its element type **and its bound**: show with `--il_display` first (before
  coding) what the IL keeps for `char[sizeof(__s)]`'s bound (a constant with the original expression, a VLA bound
  expression, or nothing). If the operand is kept, search it; if nothing is kept, an array type in a byte-range body
  is "not shown free" **only if** vlibc's `src/string.c` (`$W/third_party/vlibc/src/string.c`) has no array type in a
  byte-range definition's body; if it has one, stop and report (the record then lists the limit). Every other kind (a
  class, struct or union, a template parameter, anything not named) is "not shown free" (refused). **The trap:**
  `expr()` runs the type search on every node's type in a byte-range body (`encode.cpp` ~18029), so the free kinds must
  cover every type vlibc's six bodies use, or `tests/vlibc/string_src.c` stops verifying.
- **Declarations.** The two declaration forms (`char b[sizeof(__s)];`, `typeof(__s) q;` with `q` never read) never
  reach the expression search: give a local declaration's type in a byte-range definition's body its own call of the
  type search (and an initializer's expression, if it is not already searched), with the same `byte_range` message
  family.
- Messages: the existing `reject_byte_range` texts; say "named in a type" where the node is a declaration.
- `internal/encoding.md`: say exactly which forms are read (the free kinds, functions and arrays walked, declarations
  searched). One build round is planned; if the fix needs a second, stop and report (the fallback is the text saying
  which forms are read, with the rest a listed limit).
- A self-test case in `src/driver/selftest.cpp` only if the existing pattern there covers `byte_param_in_*` (say).

## 2. Proofs (the plan's §3 list), on one build, every build held

Build (`flock build/m4.6/build.lock cmake --build build/cmake`), then freeze the binary as `build/m4.6/s4/frozen/v2c/`
(binaries, `cerastes-fe.sh` pointing there, README with sha256 sums and the source tree object id from a temporary
index: `GIT_INDEX_FILE=build/m4.6/s4/v2c.index git read-tree HEAD && git add -A src include scripts && git
write-tree`). On it:
1. `cerastes --selftest`; the VIR self-test (expected identical to the baseline's: no `src/vir` change);
   `scripts/format.sh --check`.
2. `regen_vpr.py` into `build/m4.6/s4/v2c/vpr` and `vprdiff` against `base/vpr`: **every existing program's .vpr and
   map identical** (after the vlibc path normalisation); only V2's new files (`tests/vlibc/string_src.c`, the
   `string_src_*` twins that reach Viper) new. Any other difference is a STOP.
3. `rejections.py` against the baseline (`--base`) and `rejtexts.py`: only V2's new pins added; no existing pin's tag,
   line or text changed. Any other change is a STOP.
4. The four forms above, each in a probe (through the regeneration hook, under the self-test option
   `--cerastes_verify_selftest=vlibc_source_fixture` as `tests/vlibc/negative/string_src_*` run): `byte_range` at its
   line; and `tests/vlibc/string_src.c` through the hook: reaches Viper with no diagnostic (the test-mutator times
   it with Silicon).
5. vlibc's checks (run only; the scripts are the vlibc-owner's): `scripts/vlibc_contracts.py check`,
   `scripts/vlibc_tree.py check`, `scripts/check_vlibc_headers.sh`, `scripts/test_vlibc_contracts.py`; and Audit V2's
   S5: show that `scripts/check_vlibc_headers.sh` **fails** when `src/string.c` is absent (a copy of the vlibc tree
   under `build/m4.6/s4/edg-backend-v2c/` without the file, through `CERASTES_VLIBC_DIR` or however the script takes
   its tree; never touch `third_party/vlibc`).
Write `edg-backend-v2c-report-2.md` (a table: command, exit, counts, time) and hand back. Then stop: the orchestrator
cuts the snapshot for the re-read.
