# edg-backend-sys report 2 (M4.6 session 4: question 628's refusal, built)

**Outcome: built and proven in `build/m4.6/s4/sys-wt` (detached at `refs/tmp/m4.6-s3-final`); the patch is `build/m4.6/s4/sys.patch`
(371 lines, 11 files, `git apply --check` passes on the m4.6 worktree as it stands now). Every existing program's Viper and map is identical,
no existing rejection pin changed, the VIR self-test is identical. Not committed; no processes of mine left.** Regenerate the patch with
`build/m4.6/s4/sys-patch.sh` (it names only my files: sys-wt also holds the test-mutator's tests, the doc example and its `scripts/test_run_tests.py`
case, which are not in the patch).

## What the patch holds (design as written in `part-sys-encoder.md`, answers 1 to 4 of GO-SYS)
| file | change |
|---|---|
| `src/backend/system_read.{h,cpp}` (new) | `report_program_files_read_as_system()`: iterative walk of the include tree (explicit stack, visited set; a repeated record is `internal_inconsistency`); a record with `full_name` and `from_system_include_dir` whose canonical path `is_program_file` is reported, once per `#include` line, descendants covered; position = line `top->first_seq_number - 1` checked with `physical_file == anchor`, else the file's first position, else none |
| `src/backend/verify_config.{h,cpp}` | `is_program_file(system_dirs, cerastes_header, library_dirs, vlibc_source_dirs, path)` (not system, not library, not vlibc source; unresolvable = the program's) |
| `src/backend/back_end.cpp` | the call before `check_annotations()`, verify only; on a report `flush_diagnostics(); return;` |
| `src/backend/diagnostics.def` | `program_file_read_as_system` (one `%s`: the file as the front end names it) |
| `src/backend/CMakeLists.txt`, `scripts/object_identity.py` | the source; `EXPECTED_TU_ENTRIES` 33, `EXPECTED_TU_FILES` 32 |
| `src/driver/selftest.cpp` | 17 checks on `is_program_file` (277 -> 294) |
| `internal/encoding.md`, `internal/il-inventory.md` | a paragraph and the table of the flag, at the end of the files |
The error text is the draft of part-sys-encoder.md 2.4; it names the file as the front end spells it (`<repo>/include/../...`), long but exact; say if
the record wants the shorter `name_as_written`.

## Proofs (all in sys-wt; machine share 3: build `-j 4` under the lock, regen `-j 3`, rejections `-j 3`)
| proof | command | result |
|---|---|---|
| build | configure with bootstrap.sh's arguments (as base-wt), `flock build/m4.6/build.lock cmake --build sys-wt/build/cmake -j 4` | rc 0, 118 steps, 1m17; warnings only under third_party/edg, none in src/ |
| format | `scripts/format.sh --check` (after `format.sh` on selftest.cpp; new files checked with clang-format `-Werror`) | 132 files conform |
| selftest | `build/cerastes --selftest` | **294 checks passed** (277 + 17) |
| VIR self-test | `build/cerastes-vir-selftest ../sys/selftest`, `diff -rq base/selftest sys/selftest` | 4487 cases, 1205 rejection cases, 0 problems; **identical** |
| corpus | `scripts/regen_vpr.py --out build/m4.6/s4/sys/vpr --cerastes sys-wt/build/cerastes -j 3`, then `scripts/vprdiff.py base/vpr sys/vpr` | 11336 expected/written, 0 missing (369 s); **11322 identical, 0 differences**, 14 only in new (V2's tests of s3-final); no path normalisation needed (both name the m4.6 worktree's `third_party/vlibc`) |
| rejections | `python3 scripts/rejections.py ../sys/rejections.txt -j 3 --base base/rejections.txt` (4298 runs, 6425 lines; 1m59) | **no `removed` or `changed` line: every existing pin unchanged**; 53 `added`: 33 V2's (`tests/vlibc/negative/string_*`, `user_tree`) and 20 the test-mutator's `sysroute_*` (all with the new tag or the front end's quoted-route error, as designed). 2 MISMATCH with the header, both `tests/scalar/negative/sysroute_twice.c` (c23, c++20): it expects L8 and L9, the binary reports L9 and L10 (the file's own `#include` lines are 9 and 10: the test-mutator's pre-registered numbers are off by one; the binary is right, question 160's correction is theirs) |

## Probes (sys-wt binary, `--cerastes_verify_selftest=silicon_timeout`; files in `sys-wt/build/probes/`)
- The four constructs through `<../build/probes/h_*.h>` from `<repo>/include` (C23): `sys_1162`, `sys_1828`, `sys_1422`, `sys_138` and the construct-free `sys_free`: each **one `error #cerastes-program_file_read_as_system` at line 1, rc 2** (frozen/s3end: all five encoded, rc 3 hook message). The quoted twins: `q_free` encodes (rc 3 hook message); `q_1162` the front end's #1162.
- Nested (`p4/main.c`, `p4/main.cpp`, C23 and C++20): the route header includes `"w.h"`: **one error**, at the primary's line 1 naming `u2.h` (the nested file is covered).
- Twice: an unguarded header (`twice_unguarded.c`): **two errors, lines 1 and 2**; `quote_then_route_unguarded.c` (quotes then route): one error, line 2 (the second read is the flagged one). A guarded header: `twice.c` one error (line 1) and `route_then_quote.c` one error (line 1), `quote_then_route.c` **not refused** (rc 3, encoded): the front end's include-guard optimisation does not re-read the file, so there is no second record and the text was read once, unflagged, through the quotes. Sound; the design's "two reports for a guarded header read twice" was wrong and the encoding.md paragraph says what holds.
- vlibc route: `tests/vlibc/string_src.c` verifies to the hook (rc 3), as before. A real system header: `real.c`, `real.cpp` (`<stdlib.h>`, `<string.h>`, `<cerastes.h>`): hook rc 3, unchanged.
- `-I` of a system directory: `-I/usr/lib/llvm-21/lib/clang/21/include` + `<stddef.h>` and `-I/usr/include` + `<stdlib.h>`: one new error each at line 1 (after the front end's #1819 warning), instead of the dozens of SDK errors.
- **`/usr/local/include`: not run.** I cannot write there and `unshare -Urm` (a private bind mount) is denied (`/proc/self/uid_map: Operation not permitted`). It goes through the same `is_program_file` path as the `-I` of a system directory (the directory is `system_directories`' user directory and the front end's system one) and has a selftest check (`a -I directory named as a system directory`); the test-mutator's `-I` case in `test_run_tests.py` covers the driver level.

## Notes for the orchestrator
- Apply: `git apply build/m4.6/s4/sys.patch` in the m4.6 worktree after Commit 4 (`git apply --check` passes against the tree as of 08:1x EST; `encode.cpp` is not in it; `internal/encoding.md` and `il-inventory.md` get appended paragraphs at their ends, so a conflict is possible only if V2's commit also appends there: then re-run `sys-patch.sh` is not enough, append by hand). After the apply: re-run the selftest (294), the build and a short regen (my proofs are on `refs/tmp/m4.6-s3-final` + the patch, without the byte_param fix).
- `scripts/object_identity.py`'s TU constants are updated (33/32); nothing else of that tool.
- sys-wt stays for you (`git worktree remove --force build/m4.6/s4/sys-wt` when done; it symlinks `third_party/*`, `build/edg`, `build/tools` into the m4.6 worktree: remove the links first or `--force` follows none of them).
- Not run: macOS; Silicon; `/usr/local/include`; `tests/` runs through `run_tests.py` (not asked: one runner per session).
