# edg-backend-port report 2 (Part 2: question 628's refusal ported into the m4.6 worktree)

**Outcome: ported, built, frozen as `build/m4.6/s4/frozen/sys/`, all proofs pass.** Not committed. No process of mine is running (checked with `ps`). [R] throughout unless marked.

## What I did
1. `git apply build/m4.6/s4/sys.patch` on HEAD d6e205af (check passed first); `git add -N src/backend/system_read.{h,cpp}`.
2. Audit SYS items:
   - **S3** `src/backend/diagnostics.def`: `program_file_read_as_system` now names the third cause ("or is marked as one by "#pragma GCC system_header" (the run ends at this error, so that pragma's own refusal is not shown until this one is repaired)") and the repair adds "and remove any "#pragma GCC system_header" from it"; the two facts and the old repair are kept. Probe `prag2_q.c` prints it at `h_prag2.h` line 3.
   - **S4** `src/backend/system_read.cpp`: `primary->next != nullptr` at the start of `report_program_files_read_as_system` is `internal_inconsistency` ("the include tree has a second top-level file record", `out.internal_inconsistency = true`, returns true), with the il.c:4016-4029 / lexical.c:8208-8222 reference in a comment. Not reachable from the driver's command line, so no test or probe can produce it [I]; it shares its reporting form with the existing "record twice" check.
   - **Comment** `byte_param_in_type` in `src/backend/encode.cpp` (comment only, 4 lines): `trk_for_type_attributes` is followed to the type it stands for, its attributes are not read, a listed limit of record 0075 item 15 (V2d S5).
   - `internal/encoding.md` (the sys section): the pragma sentence corrected (a named program file marked by the pragma is reported here, a `#line`/linemarker record is the refused-above kind), the walk's shape check added. No other doc edit.
3. Build: `flock build/m4.6/build.lock cmake --build build/cmake -j 8`, rc 0, 19 steps (the cmake build also re-linked `cerastes-fe`).

## Freeze
`build/m4.6/s4/frozen/sys/` with README: `cerastes`, `cerastes-fe`, `cerastes-vir-selftest` (byte-equal to frozen/v2d's), `cerastes-fe.sh` (scripts/cerastes-fe.sh with ROOT set, as v2d's). Source tree id (`git read-tree HEAD; git add -A src include scripts`, temporary index `build/m4.6/s4/sys.index`): **8dd48f5907e9c858d60372670ffa057f286b2a2b**. Note it covers `scripts/` as of 11:41 EST, including the test-mutator's `scripts/test_run_tests.py` edit of that moment, so it will differ from a tree id taken after more edits there; `src/` and `include/` are what the binary was built from.
sha256: cerastes 0762aaf1a1b2185eebf29db29402082cd0994f0548db4cfc5c9c6e33c61453bd; cerastes-fe e69332b5e97940d68906d78e8cc702dae4564fbe4b14e8e45c9daf68f37746c7; cerastes-vir-selftest e1a5ef79...6ab9; cerastes-fe.sh 639c2588...2b62.

## Proofs (all on frozen/sys; outputs in `build/m4.6/s4/port/`)
| proof | command | result |
|---|---|---|
| selftest | `frozen/sys/cerastes --selftest` | **294 checks passed** |
| VIR self-test | `frozen/sys/cerastes-vir-selftest build/m4.6/s4/port/selftest`; `diff -rq base/selftest port/selftest` | 4487 cases, 1205 rejection cases, 0 problems; **identical** |
| format | `scripts/format.sh --check` | 132 files conform |
| object identity | `python3 scripts/test_object_identity.py` (check.sh's line; constants 33/32 as the patch set them) | 45 tests OK |
| corpus | `regen_vpr.py --out port/vpr --cerastes frozen/sys/cerastes -j 8` (137 s) | 11350 expected, 11350 written, 0 missing |
| vprdiff | `vprdiff.py base/vpr port/vpr` | 11322 compared in both: **11322 identical, 0 differences**; 28 entries only in new (a vpr+map pair is one entry) |
| rejections | `rejections.py port/rejections.txt --base base/rejections.txt --bin-dir frozen/sys -j 8` (60 s) | 4303 runs, 6430 lines; **0 removed, 0 changed, 58 added**; no MISMATCH. Against `v2d/rejections.txt`: the only difference is 22 lines = the 20 `sysroute_*` files' pins (`program_file_read_as_system` for the route ones, the front end's own tags for the `_quoted` twins) |
| rejtexts | `rejtexts.py port/rej-out frozen/sys -j 8` | 4303 files; first (command) line dropped: **0 of 4283 differ from v2d/rej-out; 0 of 4245 differ from base/rej-out** (base-wt path rewritten); 20 only in new vs v2d, 58 vs base |

The 28 new corpus entries are exactly: V2's 20 (`tests/vlibc/string_src.c` + 19 negatives, including `string_src_strcpy_first_byte.c` and `string_src_memset_return_end.c`) and 8 = 4 sysroute files x 2 modes that reach Viper (`tests/scalar/sysroute_free_quoted.c`, `sysroute_twice_quoted.c`, `tests/scalar/negative/sysroute_free_quoted_pre.c`, the doc example `system_route_fixed.c`). All sysroute files were in the worktree at regeneration time (the test-mutator had moved them in).

## Probes (frozen/sys, `--cerastes_verify_selftest=silicon_timeout`; files `build/m4.6/s4/port/p/`)
- Four constructs through `<../build/m4.6/s4/port/p/h_*.h>` from `<repo>/include` (C23: #1162, #1828, #1422, #138) and a construct-free header: **one `program_file_read_as_system` at line 1, rc 2** each. Quoted twins: the front end's own #1162, #1828, #1422, #138 (rc 2); the construct-free twin encodes (rc 3, the hook message).
- Nested (route header that includes `"w.h"`), C23 and C++20: one error at the primary's line 1.
- Twice, unguarded header: two errors, lines 1 and 2.
- **Vadefs `#include_next` route** (Audit SYS S2; clang's `<vadefs.h>` finds the program's `shadow4/vadefs.h` through `-I`): refused at the primary's line 3 in C23 and C++20.
- `-I` of a system directory: `-I/usr/lib/llvm-21/lib/clang/21/include` + `<stddef.h>` and `-I/usr/include` + `<stdlib.h>`: one new error at line 1 each. (With llvm-18's resource directory, which is not one of this driver's system directories, `<stddef.h>` is accepted, as it should be.)
- `#pragma GCC system_header` in a quoted program header: the new text, at `h_prag2.h` line 3. The pragma in the primary file itself (`prag_primary.c`): not flagged (the front end never marks the primary), rc 3 [R; unchanged behaviour, I did not compare with the base].
- Real system headers (`<stdlib.h>`, `<string.h>`, `<cerastes.h>`, C23 and C++20): unchanged (rc 3, hook). `tests/vlibc/string_src.c` through the vlibc route: rc 3, hook.
- Not run: `/usr/local/include` (cannot write there; as the builder reported), macOS, Silicon, `run_tests.py`, `scripts/check.sh`.

## Notes for the orchestrator
- S4's branch cannot be exercised by any file (EDG makes a second top-level record only for implicit inclusion or a preinclude, which the driver never passes); it has no test, it is a net.
- `scripts/rejtexts.py` does not exist; I used `internal/pending/m4.5f5/s4/tools/rejtexts.py` as v2c's reports did.
- Working-tree state: `git status` shows the patch's files modified plus `A` for `src/backend/system_read.{h,cpp}` (intent-to-add). `scripts/test_run_tests.py` and `doc/`, `tests/` changes are the test-mutator's, not mine.
- State file: `build/m4.6/s4/edg-backend-port-state.md`.
