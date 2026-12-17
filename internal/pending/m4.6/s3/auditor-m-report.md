# Audit M (question 624, the macro channel): report of the soundness-auditor

Round: one, 2026-12-16 21:23Z to 22:01Z (inside the 90-minute box). Binary: `build/m4.6/s3/frozen/m` through the
audit worktree `build/m4.6/s3/audit-m` (sha256 of `cerastes` `6ea94166...f75b`, of `cerastes-fe` `169ba7dc...8227`: both equal
`frozen/m/README` [R: `sha256sum`]). Probes and outputs: `build/m4.6/s3/auditor-m/` (`p/` programs, `il/` IL dumps, `out/`,
`regen/`, `runv.sh`). Every verify probe ran through the regeneration hook (no Silicon) except two real runs and one
`cerastes --selftest`. [R] = read in code or output I produced this round; [I] = inferred.

## Verdict

**BLOCKING: 1** (by the briefing's second criterion: a rule the record states that the code does not keep, in the unsound
direction). 6 should-fix, 9 notes.

I found **no program that verifies though wrong**: every probe of the hole is refused on `frozen/m`, every feature-macro
control is accepted, and no existing program changes. The one blocking item is the directive classifier: record 0011 item 4
says "any other shape is not exempt (fail closed)", and the classifier exempts two shapes that are code (the tail of a block
comment, the tail of a raw string literal). **No protected file on this machine has either shape**, so nothing reaches it
here; the macOS SDK and third-party headers under system directories are not determined. The repair is small (item B1).

Of the should-fix items, one is about the evidence and should be corrected in the same commit: an IL "fact" in
`internal/il-inventory.md` is false (item 1).

## Issues

### Blocking

B1. **The directive classifier is not comment-aware: two shapes are exempt though they are code.**
   `src/backend/macro_channel.cpp:163-203` (`starts_if_or_elif`, `lines_are_if_or_elif`), used by `root_is_in_if_directive`
   (`:220-246`) and the skip at `:306`, reads the physical line's text. A line that begins `#if` or `#elif` only because it is
   the tail of a block comment (or of a C++ raw string literal that spans lines), and then holds code, is classified as an
   `#if` line:
   ```
   /* a comment that shows a directive:
   #if X */ int y = PROG;
   ```
   - The front end treats line 2 as code and records an ordinary top-level invocation there: record 1 = `PROG`, parent 0,
     `start` on that line [R: `p/t5.h`, `p/t5.c`, `p/t5.il:53-59`, `cerastes-fe.sh --c23 --il_display`].
   - The classifier answers "an `#if` line" for it [R: `cls/cls.cpp` holds lines 148-203 and 250-268 of `macro_channel.cpp`
     copied verbatim, with a `main`; output: "tail of a block comment, then code -> EXEMPT", the same for `#elif` and for the
     raw string; the control "comment before the #" -> not exempt].
   So a program macro invoked from the code of such a line in a protected file is skipped by the gate, and record 0011's
   "recognised from the file's own line with continuations joined; any other shape is not exempt (fail closed)"
   (`internal/decisions/0011-verify-driver.md:80-82`) does not hold. Not shown end to end: I cannot put a file at a protected
   path. **Reach on this machine: none.** A recursive search of `/usr/include`, the clang resource directory, libc++,
   `include/cerastes.h` and vlibc for `^\s*#\s*(if|elif)\b.*\*/\s*[A-Za-z_(]` (the comment shape) and for
   `^\s*#\s*(if|elif)\b.*\)[A-Za-z_0-9]{0,16}"` (the raw-string shape) finds nothing [R]. Not determined: the macOS
   SDK (the CI platform), other distributions' headers, third-party headers under a system directory.
   Checked and not a problem: a line inside a `#define`, `#error` or string continuation (joined upward, not exempt); a
   directive inside a macro's argument list (EDG processes it as a directive, `p/a03`); a lone carriage return (EDG counts
   lines by `\n` only, like the classifier: `p/t6.il`); no file with a lone CR under `/usr/include` [R].
   Repair: scan the file from its top keeping block-comment (and raw-string) state, and answer "not exempt" for a logical line
   whose first physical line starts inside one; or the design's alternative, a directive flag in the record (an EDG change).
   Add the two shapes to `src/driver/selftest.cpp:1250-1286` (it has "a comment before the `#`", not these).

### Should fix

1. **A false IL fact in the gate evidence.** `internal/il-inventory.md:9828` (row "a macro in an attribute argument": "EDG does
   not expand a program macro named inside `__attribute__ ((...))` of a system macro's replacement list"), repeated in
   `internal/encoding.md:2612` ("Not covered: ... EDG's own macro handling of attribute arguments (not expanded, il-inventory)")
   and in `build/m4.6/s3/edg-backend-m2-report-1.md:50` (n05). It is not true. `#define __warn_unused_result__` before
   `#include "/usr/include/stdlib.h"` is refused: `the macro "__warn_unused_result__" (defined here) is expanded inside
   ".../sys/cdefs.h" at line 578` [R: `p/f01_wur_stdlib.c`, rc 2]. The builder's probe used `<stdio.h>`, which never invokes
   `__attribute_warn_unused_result__` (0 occurrences; `__wur` is empty without fortification, `cdefs.h:576-587`) [R: `grep -c`],
   so its one record is the `#if` of `cdefs.h:576`. The code is right (it refuses when the expansion happens); the inventory and
   the "Not covered" list describe an uncovered channel that does not exist. A later session that trusts the row could build an
   exemption on it. Fix: delete the row and the "Not covered" clause, or replace them by what f01 shows.
2. **A second inventory claim that cannot be reproduced.** `internal/il-inventory.md:9827`: "`-D_LIBCPP_HARDENING_MODE` and
   `#define _POSIX_C_SOURCE` ... (accepted)". The driver refuses the `-D` form: `-D of _LIBCPP_HARDENING_MODE is not supported:
   it is a reserved identifier` [R: rc 2]; so is `-D_GNU_SOURCE` [R]. Only the source `#define` is accepted (`ok_hard.cpp`, rc 3
   under the hook) [R]. Say `#define`.
3. **A program macro named by a command-line or predefined macro's replacement list is refused wherever it is used, with a false
   message.** `src/backend/macro_channel.cpp:300-305`: a record with `start.seq == 0` is a violation. Such records are the names
   inside the replacement list of a `-D` or predefined macro [R: `il/` of `p/d01_predef_repl.c`: record 12 `unsigned`, parent 11,
   `start.seq 0`]. The branch is needed: `#define unsigned signed` before `<stddef.h>` reaches `typedef __SIZE_TYPE__ size_t`
   only through the predefined macro's text, and is refused only by this branch [R: `p/d01_predef_repl.c`, rc 2]. But it also
   refuses programs that touch no protected file: `cerastes verify -DONE=1 -DLIMIT=ONE f.c` with `LIMIT` used in the program's
   own contract, and `-DLIMIT=ONE` with `#define ONE 1` in the file; both say `expanded inside "an unknown file" at line 0, a
   file that cerastes trusts` [R: `p/d02_cmdline_nested.c`, `p/d03_cmdline_names_prog.c`, rc 2; control `-DLIMIT=1`, rc 3]. Fail
   closed, but the record does not state it and the message is wrong. Fix that keeps the sound half: for an unknown `start`,
   decide by the nearest ancestor whose `start` is known (protected: violation; program text: none; no ancestor: violation).
4. **The record walk skips silently what it does not expect.** `src/backend/macro_channel.cpp:291-294`: `r == nullptr` (an
   index below `num_macro_invocation_records` that the tree does not hold) and a record with a null `assoc_macro` and a
   non-negative parent are both skipped as "a placeholder". A missing record is an invocation the gate did not see. EDG documents
   a null macro only for a negative parent (`il_def.h:17521-17524`). Make both an internal error (as the session's rule says:
   anything else is refused or is an internal error). I found no input that reaches either [I].
5. **Test gaps.** Invariant 2 is met (20 rejected test files carry the tag, 7 new accepted controls have error twins; all confirmed below). Not pinned,
   each refused today by this rule alone: (a) the `start.seq == 0` branch of item 3 (`#define unsigned signed` before
   `<stddef.h>`): load-bearing and untested, and the obvious repair of item 3 would open it; (b) a pasted name, which the builder
   left unprobed: `#define sinf(x) ...` before `<math.h>` is refused at `bits/mathcalls.h:64` [R: `p/a01_paste_sinf.c`];
   (c) `#define`, `#undef`, `#define` again (`i01`); (d) a one-token renaming macro (`#define __stream __strm`, `p/b05`);
   (e) a wrong argument count (`p/b02`); (f) a nested program macro inside libc++ under hardening
   (`_LIBCPP_VERBOSE_ABORT`, refused at `__assertion_handler:50`, `p/c07`); (g) the two shapes of item 3 that should be accepted; (h) the two shapes of B1 in the self-test.
6. **Record 0011 item 4's text does not state two things the code does.** (a) The own-use exemption
   (`macro_channel.cpp:46-49`, `:306`): a macro defined in a vlibc source file and expanded in any vlibc source file is not a
   violation. The record's "Exempt" names only `#if`/`#elif`. Under `--cerastes_verify_selftest=vlibc_source_fixture` it reaches
   across files: `tests/vlibc/negative/string_macro_while_src.c` (`#define while while`, then `#include <../src/string.c>`) is
   refused without the option and accepted with it [R: rc 2, rc 3]. Harmless (a twin is itself "vlibc source" and could write the
   wrong body directly), but the record should say it. (b) "Such a program is undefined in C23 (7.1.2, 7.1.3)" is not true of
   every refused program: a documented customisation macro of a third-party header installed under a system directory is refused
   too (every X-macro `.def` file; `GET_PASS_REGISTRY` of `/usr/include/llvm-23/llvm/Passes/TargetPassRegistry.inc`, the only
   computed include under the system directories here [R: grep]). That is the strict reading the owner chose; the record and the
   Verifying page should say the refusal is wider than the undefined cases.

### Notes

7. **The residual of the exemption (question 2), checked.** `#ifdef`, `#ifndef` and `defined X` leave no record at all, so
   they are outside the rule, not inside its exemption [R: `p/t2.il`]. What a program can select that way:
   - `<cerastes.h>`: its conditionals test only `__cplusplus`, `__has_cpp_attribute`, `__has_c_attribute`, `__CERASTES__`,
     `__STDC_VERSION__`, `CERASTES_H`, `CERASTES_ATTRIBUTES_` [R: grep of the directives]. `#undef __CERASTES__` is refused
     (`cerastes_macro_changed`), `#undef __STDC_VERSION__` is refused (`annotation_macro_changed`), `#define __cplusplus` in C
     hits the header's own `#error`, `-U` is refused by the driver [R: `p/a04`, `p/j02`, `p/j01`; `edg_args.cpp:155-162`].
   - vlibc's headers and sources: only `#ifdef __cplusplus` and the include guards `VLIBC_STRING_H`, `VLIBC_STDLIB_H`,
     `VLIBC_ALLOC_GLUE_H`, which are not reserved and can be defined in the source or with `-D`. Defining one empties the shim;
     a program's own contract on `strlen` or `malloc` is then refused (`annotation_reserved_library`) [R: `p/g01`, `p/g02`,
     `p/g03` with `-DVLIBC_STDLIB_H`].
   - system headers: nothing in a system file is trusted for its body (0011 item 5), and what a selected branch defines as a
     macro expands at the program's positions. One thing I could not close: `#define _SIZE_T` plus the program's own
     `typedef long size_t;` is accepted before vlibc's `<stdlib.h>` (front-end warning #867-D only) [R: `p/g11`, rc 3], and
     before `<string.h>` it is refused only by accident (`forall_argument_mismatch` at the shim's line 95) [R: `p/g10`]. I found
     no wrong program through it (for `malloc`/`calloc` a signed size only weakens the result). **Not determined** whether a
     contract over a signed `size_t` can say something false; a rule that the library header's `size_t` is the platform's would
     settle it. Not this channel (no invocation); it belongs to V1.
8. **Not a macro: text of a protected file in a context the program chooses.** `#include` inside the argument list of a
   program macro is processed, and the header's tokens then take the program's position, so they are verified as program text:
   fail closed [R: `p/a03` (errors at the `W(` line), `p/h01` (vlibc's contracts become the program's and are refused,
   `annotation_reserved_library`), `p/h02`]. A contract attribute written just before an `#include` is refused (EDG #3610,
   `contract_not_after_parameters`) [R: `p/e01`, `p/e02`]; `static` before vlibc's `<stdlib.h>` is refused [R: `p/e04`]. A
   macro invocation does not span the end of an included file [R: `p/b01`].
9. **EDG facts read for completeness** [R: `third_party/edg/src/macro.c`]: records are numbered 1 to `num - 1`, so the loop
    bound is right (`:1227-1232`, `:1286`); an invocation is registered at `:6547` (object-like; not `defined`, `_Pragma`, an
    inert name) and `:6608` (function-like, after the `(` is found); the two reverts (`:7386`, `:8302`) are in Microsoft-mode
    paths only (`ms_compat`, `microsoft_bugs`: `:6052`, `:7371`), which `cerastes verify` cannot select: its option list is
    closed (`src/driver/verify_main.cpp:225-300`) [R]. `#pragma pop_macro` restores the program's own `a_macro` (its
    `decl_position` is the program's `#define`), so it does not launder a macro through libc++'s `_LIBCPP_POP_MACROS`
    [R: `p/t3.il`]. A program's redefinition of a predefined macro is `is_predefined: FALSE` at the program's position
    [R: `il/a05.il`].
10. **`_Pragma` cannot ride the exemption**: every form is refused earlier by `preprocessor_state_change`: in a feature macro,
    built by pasting, and in a `-D` value [R: `p/b03`, `p/b04`, `p/c03`].
11. **Gate placement (question 3)** [R]: `cfg.out.encoded = true` is set in one place (`encode.cpp:42917`), after the gate
    (`:42833`); the driver refuses without it (`verify_main.cpp:776`); a unit with no function ends "nothing to verify", exit 2
    (`:782-789`), after the gate; all 98 diagnostics are errors, so an early return is a refusal. The hook, `--keep-vpr` and
    C++ runs go the same way (the probes above are refused under the hook, in both languages).
12. **`<cerastes.h>` uses plain identifiers in its C++ code** (`T`, `F`, `count`, `size`, `value`, `s`, `first`, ...). A
    program macro of such a name before the include breaks the header with front-end errors (`-DT=int`, `-Dcount=3`: EDG #40,
    #18) [R], or, when it still parses, is now refused by this rule. In C those `-D`s are accepted [R]. Hygiene, older than M.
13. **`library` macros.** A macro defined in a library file is not program-defined (`macro_channel.cpp:103`), so a library
    header's macro expanded in a system header is not refused. Right (the library is trusted), but the record's "in a verified
    file" reads otherwise, since a library file is a verified file.
14. **`scripts/check_edg_config.sh`**: the snapshot lacks `require MACRO_INVOCATION_TREE_IN_IL 1`; the live worktree has it
    now (lines 53-54) [R: `git diff`]. The compile-time guard is in (`src/backend/edg_il.h:47`).
15. **The live worktree has moved past the snapshot** in two test files (`tests/annotations/negative/
    macro_channel_nested_attribute.c`, `tests/vlibc/negative/string_macro_return_after_wrong.c`) [R: `cmp`]. I ran the live
    versions; both behave as their `expect:` lines say under the hook.

## The five questions

1. **Completeness.** No way found to put program text at a protected position. Refused by this rule [R, all rc 2 with the one
   tag]: function-like (z01, `<cstdio>`), object-like (`__stream`), keyword-named (`return`, `const`, `noexcept`), erasing
   (`__nonnull`), nested in a system macro's replacement list (`__attribute__`, `_LIBCPP_VERBOSE_ABORT`), through a predefined
   macro's text (`unsigned`), `-D` (`putchar`), a pasted name (`sinf`), a user header, `#undef` and redefine, a wrong argument
   count, a vlibc source macro in a library header (the twin), a program macro in a vlibc source file (zd1, zd3). Refused
   earlier by an existing rule: `_Pragma`, `#undef NULL`, `#define __SIZE_TYPE__`, `#define __n`. Not run on a protected file:
   `#include MACRO` (the record exists on a user file, `p/t2.il` record 1, and an `#include` line is not exempt by the code [I];
   the one system file with a computed include needs LLVM's types to compile). A `#pragma` line: the record exists
   (`p/t2.il` record 6) [R], verdict [I].
2. **The exemption.** Positive identification from the file's line, fail closed except the two shapes of B1. A program
   cannot make code look exempt (it does not write the protected file). The residual is safe for `<cerastes.h>` and vlibc
   (note 7); one open point on `size_t` (note 7).
3. **Placement.** No path to "verified", Silicon or a written Viper file avoids the gate (note 11).
4. **The probes of the hole** [R]: z01, z03, z04, z05, m04, m09, m10, zd1, zd2, zd3, zc1, zc2, d01, n04, i01, l06 (library
   fixture), l08, l09, z06 (`-D`), the twin: all refused with `program_macro_in_system_file`. Accepted (rc 3 under the hook):
   `_GNU_SOURCE`, `_POSIX_C_SOURCE`, `_FILE_OFFSET_BITS` (C), `NDEBUG` (source and `-DNDEBUG`), `_LIBCPP_HARDENING_MODE`
   (C++ source), `_POSIX_C_SOURCE` with `<cstdio> <cstring> <vector>`.
5. **No existing program changed** [R, partly]: `diff -rq` of the builder's two regenerations (`m/vpr-v2p`, `m/vpr-final2`,
   11323 `.vpr` each) shows no differing `.vpr` or `.map`; the only entries on one side are the 5 tests moved to
   `tests/long/vlibc/` (20 files a side). I regenerated 17 programs spread over the corpus with the frozen binary: each is
   byte-identical to both trees. The 9 pins (11 runs): output identical under `frozen/v2p` and `frozen/m`, one error each (two
   for `string_reject_fortified.c`, as before). 13 of the walker goldens sampled: unchanged.

## Reproduced and not reproduced

Reproduced: the binary hashes; `--dump_configuration` (`MACRO_INVOCATION_TREE_IN_IL 1`, `RECORD_MACRO_INVOCATIONS 1`,
`FULLY_RESOLVED_MACRO_POSITIONS 1`); the inventory's record counts (683, 653, 372; depths 4, 4, 2), record 633 of z01
(`putchar`, `start.seq 4222`, parent 0), 27 `__nonnull` records, 54 against 0 `nonnull` attributes; `cerastes --selftest`
254 checks; every new rejected test at its pre-registered line and every new accepted test reaching Silicon, in each mode
(the documentation pair too); two real runs end `verified` (`macro_channel_feature_gnu_source.c`, 7 s;
`macro_channel_after_include.c`, 2 s).

Not reproduced: the front end's time and memory figures; all 136 goldens and the walker oracle (13 goldens sampled); the full
regeneration (compared on disk, 17 re-run); `rejections.py`; `format.sh --check`; the VIR self-test; anything on macOS.

Not read: `scripts/` and `doc/` changes, the V1 and V2 parts of the tree, `pp_scan.cpp` and the insides of R4c and R4d
(observed only through probes), `macro.c` outside `:1136-1350`, `:6070-6112`, `:6262-6340`, `:6500-6625`, `:7366-7392`,
`:8280-8316`.

## Processes

Nothing of mine is running. The `java`/`z3` group seen during the round (pgid 1183905) belongs to test-mutator-7's
`viper_mutate.py` (parent 1145493); I did not touch it. I wrote only under `build/m4.6/s3/auditor-m/`; no repository file and
nothing in the vlibc clone was edited. The advisor was not called.
