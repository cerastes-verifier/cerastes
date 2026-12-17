# Soundness audit SYS (M4.6 session 4): question 628's refusal

**Verdict: PASS (0 blocking).** 5 should-fix, 6 notes. Round: 13:23 to 13:40 UTC, 2026-12-17, inside the 45-minute box.

Audited: the worktree `build/m4.6/s4/sys-wt` (= `refs/tmp/m4.6-s4-sys`; tracked files have no difference to the ref, the
untracked tests are byte-equal to it), binary `build/cerastes` sha256 `633c8c16...` [R]. Marks: [R] = read or run by me
this round, [I] = inferred. Probe files: `build/m4.6/s4/auditor-sys/p/`; outputs: `build/m4.6/s4/auditor-sys/out/`.
All probes ran the sys-wt binary with `--cerastes_verify_selftest=silicon_timeout` (rc 3 + "Silicon did not finish
within 0 seconds" = accepted and encoded; rc 2 = refused), except two Silicon runs under `timeout`.

No blocking item by the briefing's definition: I found no route a program can write by which a program file read with
the front end's system relaxations reaches the encoder unrefused, no program text admitted into an exempt class, and
no wrong program that verifies.

## Issues

1. **should fix (test fails as written)** `tests/scalar/negative/sysroute_twice.c:1-2`: expects the error at L8 and L9;
   the two `#include` lines are lines 9 and 10 of the file and the binary reports 9 and 10, in c23 and c++20 [R, run
   directly]. The binary is right; the expectation is off by one. The correction is the test-mutator's (question 160,
   reason in the header). Until then this test fails; it is not a pass.
2. **should fix (test gap)** No test pins a program file that a real system header includes. Probe `x_vadefs.c` /
   `.cpp` with `-I p/shadow4`: clang's `<vadefs.h>` (system by path) does `#include_next <vadefs.h>`, which finds the
   program's `shadow4/vadefs.h` through the user `-I` entry; it is flagged by inheritance and refused at the primary's
   line 3, both modes [R]. This is the only exercise of the walk's branch where `top` is an exempt record and differs
   from the reported file (`system_read.cpp:104`, `:132`); the suite's nested test has a program file as `top`. Also
   unpinned: a symbolic link on the route, `#include_next`, a system directory other than `<repo>/include`, a guarded
   or `#pragma once` header in both orders (all probed below, all sound).
3. **should fix (message)** `src/backend/diagnostics.def:142-148` with `back_end.cpp:37-41`: when the flag comes from a
   `#pragma GCC system_header` (or a flag-3 linemarker) in a quoted program header, a later `#include "h.h"` in that
   header is reported as "found through a system include directory or is included by a system file ... include it with
   quotes" (probe `prag2_q.c`: `"h_prag2.h", line 3`), and the early end hides the real cause
   (`system_header_pragma_in_verify` at line 2). The file is already included with quotes, so the named repair does
   not apply. Refused either way; the user is sent to the wrong line.
4. **should fix (positive identification)** `src/backend/system_read.cpp:71-119`: the walk starts at
   `il_header.primary_source_file` and follows `first_child_file`/`next` below it only. EDG appends further top-level
   records to `primary->next` when a file is pushed at input-stack depth 0 (`il.c:4016-4029`; `lexical.c:8208-8222`).
   Under the driver's command line none exists: implicit inclusion is off by default (`host_envir.h:1014`) and the
   driver passes neither `--implicit_include` nor a preinclude [I, code read; not measured]. The session's rule is
   "accept exactly the shapes named": a non-null `primary->next` should be an `internal_inconsistency`, or be walked.
5. **should fix (invariant 8)** No page under `doc/modules/ROOT/pages` mentions `system_route` or
   `program_file_read_as_system` in the snapshot [R, grep]; the two examples
   (`doc/modules/ROOT/examples/verifying/system_route_{rejected,fixed}.c`) exist and behave as their `expect:` lines
   say. The page is owed in this milestone.
6. **note (the rule leans on an older gate for linemarkers)** `system_read.cpp:79` skips records with no `full_name`,
   and the draft says such a record "is refused in a verified file above". True, by `reject_line_directives_pass`
   (`encode.cpp:42856-42897`, called unconditionally first in `verify_encode`, `:42913`), which runs after
   `check_annotations` and only when it reported nothing (then another error refuses the run). So for this one shape
   the sentence "the back end's first check, before every rule that reads a position as its author" does not hold.
   Shown: `lm_primary.c` (`# 3 "lm_primary.c" 2 3` then `int m = 'ab';` then `# 6 "lm_primary.c" 2` in the primary
   file): no #1422 is printed, so the text was read relaxed, and the run is refused with two
   `line_directive_in_verify` and no `program_file_read_as_system` [R]. The mechanism is my reading of
   `preproc.c:2584-2590` (the marker overwrites the flag of the current record and the second marker clears it, so
   the walk's net at `system_read.cpp:84-89` sees nothing) [I]. Five linemarker/pragma shapes probed, all refused.
7. **note (exempt class wider than its check)** The vlibc source class is every file strictly below `<vlibc>/src`
   (`verify_config.cpp:133-137`); `scripts/check_vlibc_headers.sh:33` compiles only `*.c` found there. Tests already
   reach `<../src/alloc_glue.h>` through the route. It is covered today because `alloc_core.c:38` and
   `alloc_glue_posix.c:12` include it with quotes [R]; a file below `src/` that no `.c` includes would be exempt and
   unchecked. Same shape for the library class (any depth below `include/vlibc`; the script reads `"$shim"/*.h`, `:63`;
   older than this diff). Tool tree only, not a program route. I ran the script: "11 compilations as non-system files,
   no diagnostics ... src/alloc_core.c src/alloc_glue_posix.c src/string.c", rc 0 [R].
8. **note** `src/driver/verify_main.cpp:516-528`: with `--cerastes_verify_selftest=vlibc_source_fixture` the compiled-in
   fixture directory joins the exempt class; its files are not covered by `check_vlibc_headers.sh`. Only a primary
   directly in that directory can use it, and no test reaches a fixture file through a system route (the only `<../`
   routes under `tests/vlibc` are `<../src/string.c>` and `<../src/alloc_glue.h>`) [R, grep].
9. **note (position)** A directive continued with a backslash is reported at its last line (`w_multi.c`: directive on
   lines 2-3, error at line 3): `first_seq_number - 1` is the line read last (`system_read.cpp:44`).
10. **note (test strength)** `tests/scalar/negative/sysroute_early_end.c` and
    `test_the_new_error_alone_ends_the_run` assert that `old_outside_ensures` is absent, and neither has a twin that
    shows it present without the route. It is not vacuous: the same program with the include in quotes
    (`early_q.c`, `.cpp`) and the unittest's text without `-I` (`early_t.c`) both give `old_outside_ensures` [R].
11. **note (counts)** My diff of the builder's rejection lists (`base/rejections.txt` against `sys/rejections.txt`) has
    0 removed or changed lines and 58 added (22 `sysroute`/`system_route`, 36 `tests/vlibc`); the builder's report
    says 53 (20 + 33). Not reconciled; the list may have been regenerated after the report. No existing pin differs
    either way.

## What I reproduced and what I did not

Reproduced [R]:
- The refusal on the baseline route in C and C++; the quoted twin gives #1422; the construct-free quoted twin encodes.
- `build/cerastes --selftest`: 294 checks passed.
- Every new test file run directly in its modes: all match their `expect:` lines except `sysroute_twice.c` (issue 1).
  With Silicon: `tests/scalar/sysroute_free_quoted.c` verified (2 functions), `sysroute_free_quoted_pre.c`
  `precondition` at line 14, as expected.
- `internal/il-inventory.md`'s table, rows quote / route / nested / `<g.h>` through `-I` / primary, from
  `--il_display` on the driver's own front-end arguments (`out/il1.txt`): flag absent, TRUE, TRUE (inherited), absent,
  absent; `first_seq_number - 1` is the include line. The `-I` of a system directory row by behaviour only
  (`early_t.c -I<clang resource dir>`: refused naming that directory's `stddef.h`); the vlibc row by behaviour only.
- Identity: `diff -rq base/vpr sys/vpr` differs only in `MANIFEST`, `.regen.lock` and 28 files only in `sys/vpr` (V2's
  `tests/vlibc` tests). I regenerated `tests/scalar/or_assign.c` (c23, c++20) and `enum_eq_signed_ok.c` (c23) with the
  sys-wt binary: byte-equal `.vpr` and `.map` to both trees; `tests/vlibc/string_src.c` equals `sys/vpr` and still
  encodes through the vlibc route.

Not reproduced / not run: the full regeneration (11336 files), the rejections run, the VIR self-test, `format.sh`,
`run_tests.py` and `test_run_tests.py` (one runner per session; another agent's was running), macOS, the survey over
8735 sources, a header physically in `/usr/local/include` (root-owned; read in code, see Decision 1). Not read:
`part-sys-encoder.md` sections 2, 3, 4, 6, 7; `encode.cpp` beyond `reject_line_directives_pass` and the head of
`verify_encode`; `annotation_checks.cpp`; `macro_channel.cpp`.

## Decision 1: the two facts, and routes

The front end's relaxation is keyed on one fact: `seq_is_in_system_header` (`il.c:4871`) reads
`from_system_include_dir` of the logical record; `in_system_header()` (`il.h:3529`) is the same predicate at the
current token; two sites read the input-stack copy of the flag (`macro.c:6296`, `symbol_tbl.c:11519`), which equals a
named record's flag [R]. The flag is set for a named file only in `push_input_stack` (`lexical.c:8155-8161`: the
includer has it, or the directory entry is a system one) [R]. So the rule covers every relaxation, not only the four
promoted errors. `is_program_file` (`verify_config.cpp:174-180`) is the complement of three canonical-path tests; an
unresolvable path is the program's [R].

| route | probe | result |
|---|---|---|
| `<../..>` through `<repo>/include`, C and C++ | `base_sys.c`, `.cpp` | refused, line 1 |
| through `/usr/include` | `r7_usrinc.c` | refused |
| through the `/usr/local/include` directory entry | `r7_usrlocal.c` | refused |
| `#include_next <../..>` | `r1_next.c` | refused (after EDG's warning #1662) |
| `#import` | `r2_import.c`, `.cpp` | EDG error #11, both modes |
| C++ `import <..>;`, `import "..";` | `r3_hu.cpp`, `r3_huq.cpp` | EDG catastrophic #3070 |
| `__has_include(<../..>)` only | `r4_has.c` | no file read; accepted |
| symlinked directory on the route | `r8_link.c` | refused |
| symlink through the library directory then `..` | `lex1.c`, `lex2.c` | the kernel's path is opened (the library's file), never the lexical one: EDG's open and `realpath` agree |
| angle include of an absolute path | `r8_abs_angle.c` | not flagged; #1422 printed |
| marked file includes by quotes / by absolute path | `r6_q.c`, `r6_abs.c` | one error, at the primary's line |
| real system header includes a program file found through `-I` | `x_vadefs.c`, `.cpp` | refused at the primary's line (issue 2) |
| `-I` cannot shadow a header a system directory has | `r5_shadow.c`, `r5b.c` | shadow never read (system entries come first) |
| `-I` of a system directory | `early_t.c -I...` | refused, line 1 |
| `#pragma once` header: quotes then route | `m_once_qr.c`, `m_oncef_qr.c`, `.cpp` | not re-read: #1422 from the quoted read; the construct-free one is accepted (text read once, unflagged: sound) |
| `#pragma once` header: route then quotes | `m_once_rq.c` | refused, line 1 |
| flag set or cleared by linemarkers, primary and route | `lm_primary{,2,3}.c`, `lm_route.c` | refused (issue 6) |
| `#pragma GCC system_header` in a quoted header | `prag_q.c`, `prag2_q.c` | refused (issue 3) |
| relaxed construct in a system macro's body, or in `-D` | `m_prid.c`, `d_mc.c` | error at the program's use site: not relaxed |

Read in code, not run: a header physically in `/usr/local/include` is flagged (the driver passes the directory as
`--sys_include`, `verify_main.cpp:534-537`) and is the program's by path (`verify_config.cpp:58`, `:72-82`), so it is
refused [I]. `-U` is refused by the driver and `#undef` of a predefined macro by `annotation_macro_changed`, so those
are no way to redirect a system header's includes [R].

## Decision 2: the exemptions

No program route found. A system file needs a canonical path strictly below a platform directory (all four are
root-owned 755 on this host [R]) or equal to `<repo>/include/cerastes.h`; a library file one below
`<vlibc>/include/vlibc`; a vlibc source one below `<vlibc>/src`. Canonical paths are physical: a program symlink into
an exempt directory reads the exempt file's own text (`lex2.c`, `lex3.c`), a link out of one is the program's
(selftest checks, 294 passing). No directory comes from the command line or the environment
(`verify_main.cpp:487-528`). A program file that an exempt marked file includes is flagged and refused (`x_vadefs.c`).
Not determined: whether the configure-time scrape on macOS can list a user-writable directory (for example
`/Library/Frameworks`) as a platform system directory; `cerastes --cerastes_print_edg_command c23` on the CI image
would settle it. That is the path rule's own question, older than this diff. Issues 7 and 8 are the tool-side notes.

## Decision 3: the early end

`back_end.cpp:37-41` returns after `flush_diagnostics()`, which adds the reports to EDG's error count
(`diagnostics.cpp:293`), so the driver returns 2 at `verify_main.cpp:765`; even with a zero status `cfg.out.encoded`
is false and the driver returns 3 (`:776`) [R]. Probes: `base_sys.c --keep-vpr=<path>` without the hook: rc 2, no
`.vpr` written, no Silicon started; `early2.c` (a route include plus a `goto` past an initialization): the new error
only. When EDG itself reports an error the back end is not reached (`early.c`: EDG's #20 alone). Existing verdicts:
see the identity checks above.

## Decision 4: the walk

`full_name == NULL` records: issue 6. A repeated node is `internal_inconsistency`, exit 3 (`system_read.cpp:124-129`)
[R, read]. Anchor / top / covered, run: the include at a header's line (`w_mid.c`: `"h_mid.h", line 2`); three errors
for three route lines with `<stdlib.h>` between and a quoted read after (`w_first.c`: lines 1, 2, 4); an empty file
(`w_empty.c`); a macro-named include (`w_macro.c`); a header whose last line is the include with no newline
(`w_noeol.c`); an exempt `top` (`x_vadefs.c`). The two fallback positions (`system_read.cpp:55-63`) and the primary
net (`:84-89`) were not reached by any probe [I that they are unreachable from a program]. Top-level siblings:
issue 4.

## Seen in passing (older than this diff)

- `lm_primary3.c`: a flag-3 linemarker on line 2 is reported as `system_header_pragma_in_verify` at line 3
  (`encode.cpp:42892-42895`'s heuristic takes any flagged same-name record for the pragma).
- `cerastes --help` lists `-U<name>`; the driver refuses every `-U`.

## Processes

None left. My two Silicon runs ended by themselves (rc 0, rc 1). The `java`/`z3` and `run_tests.py` processes visible
during the round belong to another agent (the m4.6 worktree's `build/cerastes`, `tests/vlibc/negative`); I did not
touch them.
