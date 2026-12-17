# edg-backend-port report 3 (Part 3: Audit SYS2 S1, the primary file's continuation)

**Outcome: done, built, frozen as `build/m4.6/s4/frozen/sys2/`; all proofs pass; nothing committed; no process of mine running** (the java/z3/`cerastes verify` in `ps` are the test-mutator's, under /tmp/tmp*). [R] unless marked.

## The change (`src/backend/system_read.cpp` only, plus `internal/encoding.md`)
Diff against frozen/sys's file: `build/m4.6/s4/port3/system_read.diff` (85 lines). In words:
- A top-level sibling of the primary (`primary->next`, then its own `next`) is accepted only if `c->full_name == primary->full_name` (pointer-equal: `clone_current_input_file` does `*new_file = *old_file`, lexical.c:8369-8427, confirmed) and it is not seen twice; it is the primary's *continuation*. Any other top-level record (a null primary name, a different name, a repeat) stays `internal_inconsistency` (message now "the include tree has a top-level file record that is not the primary file's continuation").
- Each continuation is a walk root like the primary: its children are read as the primary's own unmarked text. The continuation record itself is never reported and is never "marked" (`Frame::continuation`; `marked` is false for it), even if a linemarker's flag 3 set `from_system_include_dir` on it. Order: the primary's children, then each continuation's, in include order.
- **Anchor = the primary**, not the continuation. Found by probe: with the continuation as anchor the report had no position, because `physical_file(seq)` returns the primary's record for every physical line of the primary file (`conv_seq_to_physical_file_and_line` follows the clone back). So a route include after the pair is reported at its own line. (This is the same cause as S2 for a quoted header, which is not taken: lm4/lm7 below.)
- Comment at the branch corrected (it named implicit inclusion and a preinclude, wrong: implicit inclusion goes below the primary, lexical.c:8208-8218; the real route is the linemarker/`#line` clone); `internal/encoding.md`'s "The tree's shape is checked" sentence replaced with the same account.
- The record draft `build/m4.6/s4/drafts/0011-item4-628.md:23` ("a second top-level record is an internal error") is the orchestrator's; it needs the same correction: *a top-level record that is not the primary file's continuation (a clone with the primary's own file name, made by a linemarker or `#line` that resumes the primary) is an internal error*. Not edited by me.

## Freeze: `build/m4.6/s4/frozen/sys2/` (README, sha256)
Cut 17:0xZ-ish (see README; **the first sys2 cut, at 17:00Z, was replaced** before any proof used it: it anchored at the continuation and gave no position; its regeneration was killed, its output removed). Source tree ids: **src 85dfcabdf7a9feb95e7a8b801cd12573b110cf47, include 3f01eb4196f564097a55efc0d4e7994e63e8dbc7** (frozen/sys: src 3d3e11a9..., include same). sha256 cerastes c7ca3bed69efb01ae081e401860af2da0e2a68553178f94a11b68c0cc601d921; cerastes-fe bca82ffe...6462; vir-selftest and cerastes-fe.sh as frozen/sys. Build: `flock build/m4.6/build.lock cmake --build build/cmake -j 8`, rc 0, no warnings in src/.

## Proofs on sys2 (outputs `build/m4.6/s4/port3/`)
| proof | result |
|---|---|
| `cerastes --selftest` | 294 checks passed |
| `cerastes-vir-selftest` + `diff -rq base/selftest` | 4487 / 1205, 0 problems; identical |
| `scripts/format.sh --check` | 132 files conform |
| `scripts/test_object_identity.py` | OK |
| `regen_vpr.py --out port3/vpr --cerastes frozen/sys2/cerastes -j 8` | 11350 expected, 11350 written, 0 missing (157 s) |
| `vprdiff.py base/vpr port3/vpr` | **11322 identical, 0 differences**; 28 only in new = V2's 20 + the 4 sysroute files x 2 modes (as report 2) |
| `vprdiff.py port/vpr port3/vpr` (frozen/sys's tree) | 2 unexpected: `doc/.../system_route_fixed.c.c23` vpr and map: the test-mutator rewrote that doc example after my regen of frozen/sys (it now includes `tests/scalar/headers/sysroute_free.h`); not an encoder change [I: not re-diffed with the old example] |
| `rejections.py port3/rejections.txt --base base/rejections.txt --bin-dir frozen/sys2 -j 8` | 4307 runs, 6434 lines: **0 removed, 0 changed, 62 added, no MISMATCH**. Against the frozen/sys record the only difference is 4 lines: `sysroute_linemarker_pair.c` (c23, c++20: `cerastes-line_directive_in_verify` @ 8) and `sysroute_linemarker_route.c` (c23, c++20: `cerastes-program_file_read_as_system` @ 12), the test-mutator's new pins, each matching its own `expect:` |
| rejection texts (`rejtexts.py`, first line dropped) | 4307 files: 0 of 4245 differ from base's; 0 of 4303 differ from frozen/sys's; 4 only in new (the linemarker pair) |

## Probes (sys2, hook `silicon_timeout`; files in `build/m4.6/s4/auditor-sys2/p/`, my own in `port3/p/`)
| file | frozen/sys | frozen/v2d | frozen/sys2 |
|---|---|---|---|
| `lm1.c` (pair `# 1 "foo.h" 1` ... `# 4 "<primary>" 2`) | internal_inconsistency, rc 3 | `line_directive_in_verify` @ 1, rc 2 | **`line_directive_in_verify` @ 1, rc 2** |
| `lm1cpp.cpp` (C++20) | rc 3 | @ 1, rc 2 | **@ 1, rc 2** |
| `lm2.c` (the pair closed with flags `2 3`, then an excess initializer) | rc 3 | @ 1, rc 2 | **`line_directive_in_verify` @ 1, rc 2**: refused by the linemarker check (`reject_line_directives_pass`), which runs because this pass reports nothing; the flag-3-marked continuation is not reported |
| `port3/p/lmr1.c` (pair, then `#include <../.../h_1422.h>` on line 4) | rc 3 | (not run) | **`program_file_read_as_system` @ 4** (the include line) |
| `port3/p/lmr2.c` (same, pair closed with `2 3`) | rc 3 | | **`program_file_read_as_system` @ 4** |
| `port3/p/lmr3.c` (pair, `#line 20` on line 5, route include on line 6) | rc 3 | | `program_file_read_as_system` reported @ **5** (the line of the `#line` directive: off by one; the include is on line 6. The error is correct, the line is the physical line of the sequence number before the header's first line, which a `#line` in between shifts; the file is a `#line` file refused anyway; not changed, listed) |
| `lm5.c` (pair opened, route include inside) | | 2 `line_directive_in_verify` | `program_file_read_as_system` @ `foo.h` line 1: **unchanged from sys** |
| `lm4.c`, `lm7.c` (S2: pair inside a quoted header, then a route include / flags `2 3` then an excess initializer) | refused, rc 2, no position | `line_directive_in_verify` @ 1 | **unchanged from sys, byte-identical output**: `program_file_read_as_system`, no position, rc 2. The fix touches only the primary's continuation, so S2 is exactly as it was |
| `lm3 lm6 lm8 lm9 lm10 pg1 pg2 pg3 lm0` | | | byte-identical outputs to the auditor's (`cmp`): all unchanged |
Not run: `/usr/local/include`, macOS, Silicon, `run_tests.py` (one runner is the test-mutator's), `check.sh`.

State file: `build/m4.6/s4/edg-backend-port-state.md`.
