# Soundness re-read SYS2: question 628's refusal as ported onto Commit 4

**Verdict: PASS (0 blocking).** Two should-fix items, four notes. Started 16:48Z, closed 16:58Z (inside the 30 minutes).
Binary read: `build/cerastes`, cmp-equal to `build/m4.6/s4/frozen/sys/cerastes` (sha256 0762aaf1...53bd) [R].
Every probe below went through `--cerastes_verify_selftest=silicon_timeout` (no Silicon proof ran); files and outputs are in
`build/m4.6/s4/auditor-sys2/p/`. [R] = read in code or in output I produced; [I] = inferred.

## Blocking
None. No program file read with the front end's system relaxations reached the encoder unrefused in any probe, no
program text was admitted into an exempt class, no wrong program verified.

## Should fix

**S1. SF4's branch is reachable from a program a user can write, and it turns a designed refusal into a tool failure.**
`src/backend/system_read.cpp:83-91`.
- A linemarker pair in the primary file, the shape of any preprocessor output (`gcc -E`), makes a second top-level
  record: `# 1 "foo.h" 1` ... `# 4 "<the primary's name>" 2`. EDG pops its cloned stack entry and resumes the primary
  through `record_resumption_of_source_file(NULL, ...)` (`third_party/edg/src/preproc.c:2576`, `il.c:4213-4233`), which
  calls `clone_current_input_file` (`lexical.c:8369-8427`); line 8397 `old_file->next = new_file` links a copy of the
  primary's record as `primary->next` [R].
- Probe `p/lm1.c` (C23) and `p/lm1cpp.cpp` (C++20), ported binary: `error #cerastes-internal_inconsistency: ... the
  include tree has a second top-level file record`, **rc 3**, no file or line [R].
- Same file on Commit 4's binary (`frozen/v2d/cerastes`): `"...lm1.c", line 1: error #cerastes-line_directive_in_verify`,
  **rc 2** [R].
- So the run is refused either way (fail closed, hence not blocking), but the port changes a user-writable program's
  outcome from a user error at its C line to an internal error with exit 3 and no position (invariant 7). No existing
  test has the shape (the builder's rejections diff shows 0 changed; `reject_line_directive.c` uses `#line`) [R].
- The builder's claim is disproved: port report 2, "S4's branch cannot be exercised by any file ... it has no test, it
  is a net". The comment at `system_read.cpp:83-85` is wrong on both counts: implicit inclusion at depth 0 is put *under*
  the primary (`lexical.c:8208-8218`), and the route that does exist (the linemarker clone) is not named. The record
  draft `build/m4.6/s4/drafts/0011-item4-628.md:23` repeats "an internal error".
- The check itself is doing real work: with flags `2 3` (`p/lm2.c`) the clone is the primary's own continuation marked
  as a system file, and files included after the pair hang below the clone, where the audited patch's walk never looked.
- Repair, either: (a) identify the clone positively (a top-level sibling whose `full_name` is the primary's, pointer-equal
  since it is a struct copy), walk its children as the primary's and leave the linemarker to `line_directive_in_verify`,
  any other top-level record staying `internal_inconsistency`; or (b) keep the refusal but report it as the linemarker's
  user error. Either way `p/lm1.c` is a ready must-fail test, and the comment, the record draft and `internal/encoding.md`
  need the correction.

**S2. `program_file_read_as_system` with no position when the marked file is reached past a linemarker pair in a quoted
program header.** `src/backend/system_read.cpp:38-64` (falls through to `report_at(..., DiagPos(), ...)` at line 63).
- `p/lm4.c` (header `lm4.h`: pair, then `#include <../build/.../h_ex.h>`): refused, rc 2, message has no file or line [R].
- `p/lm7.c` (header `lm7.h`: pair closed with flags `2 3`, then an excess initializer): refused, rc 2, no file or line;
  the file named is `lm7.h` itself, whose continuation record the linemarker marked, a cause the message's three causes
  do not include [R].
- `p/lm5.c` (pair opened in the primary, route include inside it): reported at `"foo.h", line 1`, the linemarker's name [R].
- Rare (the user wrote linemarkers), and each is still refused; invariant 7 asks for a C line.

## Notes
- N1. `system_read.cpp:72-75`: `primary == nullptr` returns false (the run goes on). Not the port's change; unreachable
  [I], but it is the one shape the walk passes without naming it.
- N2. Under `--cerastes_verify_selftest=vlibc_source_fixture` everything strictly below `tests/vlibc/negative`, at any
  depth, is a vlibc source file and so exempt from this rule (`verify_config.cpp:133-137`, `path_is_under`). A twin there
  that reached another file of that directory through a system route would be read with the relaxations, unrefused [I].
  Self-test only, one compiled-in directory, the primary must lie directly in it (`p/lm0.c` with the option: refused,
  rc 2 [R]). Not probed with a file inside: I may not write there.
- N3. A vlibc source file is, by V2's design, read as a system file (`#include <../src/string.c>`) and this rule exempts
  it by path, so the front end's relaxations do apply to vlibc's own text; record 0075 item 15 covers that with
  `scripts/check_vlibc_headers.sh` compiling the sources as ordinary files. I read that script's lines 16-119 by grep
  only and did not run it.
- N4. `#pragma GCC system_header` in the primary file (`port/p/prag_primary.c`): EDG warning #2320-D, no marking, the
  file is encoded (rc 3, hook). As the builder reported; unchanged behaviour [R on the port only].

## The four items of the briefing

**1. The diff against the audited patch: exactly the patch plus (a), (b), (c)** [R]. Compared the added and removed
lines of `git diff HEAD -- src` with `sys.patch`, file by file (`auditor-sys2/port.diff`):
- identical: `CMakeLists.txt`, `back_end.cpp`, `system_read.h`, `verify_config.cpp`, `verify_config.h`, `selftest.cpp`;
- `diagnostics.def`: the message text only, (a);
- `system_read.cpp`: nine added lines, the `primary->next` check and its comment, (b). It refuses any second record; it
  does not follow one;
- `encode.cpp`: a four-line comment in `byte_param_in_type` replacing one line, (c). Nothing else.
The patch's three non-`src` files (`internal/encoding.md`, `internal/il-inventory.md`, `scripts/object_identity.py`)
were not compared.

**2. SF4.** Positive identification holds for named records: every record below the primary is visited, a record seen
twice and a second top-level record are internal errors. Records without a file name are passed over by design and
left to two later checks; I probed those and each refused [R]: `lm3.c`, `lm6.c`, `lm8.c`, `lm9.c`, `lm10.c` (`%:`
spelling) `line_directive_in_verify`; `pg1.c` `system_header_pragma_in_verify`; `pg2.c` (`_Pragma`)
`preprocessor_state_change`; `pg3.c` (include after the pragma) the new error at `pg3.h` line 3.
A second top-level record from the command line: none. The driver's EDG command is fixed and accepts only `-I`, `-D`,
`-U` from the user (`src/driver/verify_main.cpp:263-304`, `463-625`), with no preinclude, PCH or implicit-inclusion
option [R]; EDG's `getenv` uses name no preinclude variable (`USR_INCLUDE` adds a system directory, whose files this
rule then refuses by path) [R by grep, `USR_INCLUDE` not probed]. From program text: yes, S1; refused, as an internal
error.

**3. V2 interaction.** The exemption is decided only by `realpath` of the record's `full_name` against the compiled-in
`<vlibc>/src` (`il_query.cpp:180-199`, `verify_config.cpp:133-137`); the front end's flag plays no part [R].
- A program file under a look-alike path through the system route: `vl1.c` (`<../build/.../p/vl/src/string.c>`) and
  `vl2.c` (through vlibc's own directory, `<../src/../../../build/.../vl/src/string.c>`): both refused with
  `program_file_read_as_system` at line 1 [R].
- A program header pulled in by vlibc's source: `string.c` includes only `<vlibc/string.h>` and `<stddef.h>`; a `-I`
  directory cannot shadow either, the system directories are searched first (`vl3.c`, `sh1.c`, `sh2.c` with `#error`
  shadows: none reached) [R]. One that were reached would be marked and refused by path [I; the builder's vadefs probe,
  re-run below, is that case].
- Another vlibc source through the route (`al1.c`, `<../src/alloc_core.c>`): exempt by path, reaches the encoder,
  refused there (`unsupported_type`) [R].
- The fixture option: see N2.
I found no route by which a program's text gets the exemption.

**4. The port report, spot-checked** [R]:
- Regeneration identical: reproduced. sha256 of every `.vpr` and `.map` under `base/vpr` and `port/vpr`: 22644 files in
  both, 0 different; 56 only in port (the 28 new entries); every port file written after 16:41Z, link count 1. I
  regenerated `tests/scalar/abs_value.c` and `tests/scalar/sysroute_twice_quoted.c` (c23) with the current binary: Viper
  and map byte-equal to `port/vpr`.
- Probes re-run, all as reported: `prag2_q.c` at `h_prag2.h` line 3; `x_vadefs.c` with `-I shadow4` at the primary's
  line 3; `twice_unguarded.c` two errors, lines 1 and 2; `prag_primary.c` not flagged, rc 3.
- Not reproduced (not re-run): the self-tests, format, object identity, the rejections and rejection-text diffs.
- Disproved: "S4's branch cannot be exercised by any file" (S1).

## Not read, not run
- Audit SYS's report, the design file and the record draft beyond line 23; the docs, tests and scripts parts of the
  working tree (`scripts/test_run_tests.py`, the `sysroute_*` tests, the doc pages).
- No Silicon proof, no `run_tests.py`, no `check.sh`, nothing on macOS, nothing with `/usr/local/include`.
- EDG's configuration dump: my `--dump_configuration` call printed nothing, so whether implicit inclusion is compiled in
  is not determined; it would not matter here (those records are children of the primary and are never marked,
  `lexical.c:8155-8163`, `8208-8218`) [I].
- Processes: none of mine left; the `java`/`z3` seen in `ps` belong to the test agent's `test_run_tests.py` (pgid
  2426040), not touched.
