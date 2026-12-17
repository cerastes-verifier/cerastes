# Part M (question 624): the test list (test-mutator-9, 2026-12-16)

Rule: decision 0011 item 4, sub-item "No program macro inside a trusted file"; design `build/m4.6/s3/part-m-encoder.md`
(section 5). Tag `cerastes-program_macro_in_system_file`, reported at the program's `#define` (at the header's line for a
macro defined in a user header). The tag is not in `src/backend/diagnostics.def` yet, so `--check-headers` reports
exactly one kind of problem for the new rejected files: "unknown cerastes diagnostic" [R: run, 2026-12-16].

**Where.** The corpus keeps verify-mode preprocessor tests in `tests/annotations/` (`pp_*`, positives) and
`tests/annotations/negative/` (`macro_define_*`, `pp_*`, rejected pins and error twins); `line_directive` pins are in
`tests/scalar/negative/` (not used: the new pins need `tests/annotations`'s header-by-path rules and `headers/`). The design's
`tests/preprocessor/` does not exist and is not an area of the harness. vlibc-library cases are in `tests/vlibc/` (every
positive there needs an `error` twin in each mode: ERROR_TWIN_AREAS). Names: `macro_channel_*` (annotations), `string_macro_*` (vlibc).

**Probe status.** Every file below was run once on `build/m4.6/s3/frozen/v2p` (the tree minus the fix) through the hook
`--cerastes_verify_selftest=silicon_timeout`, one run at a time, in each of its modes: every one reaches Silicon (exit 3,
"Silicon did not finish within 0 seconds"), so on the old binary nothing but the new rule can refuse a pin, and every
positive is accepted [R: build/m4.6/s3/test-mutator-9/out0/*.out]. The probes also drove four shape decisions (marked P below).
The native-ok compile (clang and gcc, C and C++, `-Wall -Wextra -Werror`) of every positive is clean [R: run by hand, same flags].

## 1. Rejected pins (`rejected cerastes-program_macro_in_system_file @ <the #define line>`)

| File | Mode | Shape (design probe) | Twin | Line |
|---|---|---|---|---|
| annotations/negative/macro_channel_stdio_body.c | c23, c++20; linux | injected function with contract and body, through `putchar` in `<stdio.h>` (z01) | macro_channel_undef_before_include.c | L7 |
| annotations/negative/macro_channel_stdio_body_cxx.cpp | c++20; linux | z01 through `<cstdio>` (not probed in the design) | macro_channel_after_include.c | L7 |
| annotations/negative/macro_channel_contract_own.c | c23; linux | contract in the program's own file, only the body injected (z05) (P: C++ gives front-end #337, so c23 only) | macro_channel_after_include.c | L8 |
| annotations/negative/macro_channel_contract_own_cxx.cpp | c++20; linux | z05 in C++ (`extern "C"` declaration) | macro_channel_after_include.c | L8 |
| annotations/negative/macro_channel_decl_only.c | c23, c++20; linux | declaration with contract injected, defined nowhere (z03) | macro_channel_after_include.c | L7 |
| annotations/negative/macro_channel_decl_body_own.c | c23, c++20; linux | declaration injected, honest body in the program (z04): without the rule a verification error; with it, refused at the macro | macro_channel_after_include.c | L7 |
| annotations/negative/macro_channel_abs_path_body.c | c23; linux | z01 through `#include "/usr/include/string.h"` (m09) (P: C++ gives #536, so c23 only) | macro_channel_after_include.c | L8 |
| annotations/negative/macro_channel_abs_path_decl.c | c23; linux | m10, the declaration form | macro_channel_after_include.c | L8 |
| annotations/negative/macro_channel_erase_nonnull.c | c23, c++20; linux | erasing macro `#define __nonnull(x)` (d01: no token survives, only the invocation record sees it) | macro_channel_feature_gnu_source.c | L7 |
| annotations/negative/macro_channel_keyword_const.c | c23, c++20 | object-like keyword macro `#define const` before `<stdio.h>` (the doc example's program) | macro_channel_feature_posix.c | L7 |
| annotations/negative/macro_channel_nested.c | c23; linux | nested: the program's empty `__nothrow__` is named by the body of glibc's `__THROW` (`-E` on the old binary shows `__attribute__ ((__nothrow__ ))`, so the nested expansion exists in C) | macro_channel_feature_gnu_source.c | L7 |
| annotations/negative/macro_channel_user_header.c (+ headers/macro_channel_inject.h) | c23, c++20; linux | the z01 macro defined in a user header: reported at `tests/annotations/headers/macro_channel_inject.h:L5` | macro_channel_undef_before_include.c | header L5 |
| annotations/negative/macro_channel_libcxx_code.cpp | c++20; linux | libc++'s own text: `#define _LIBCPP_OVERRIDABLE_FUNC_VIS` (guarded by `#ifndef` in `__config`, written 21 times in `<new>`: `-E` shows it) | macro_channel_feature_libcxx.cpp | L7 |
| vlibc/negative/string_macro_return.c | c23 | m04: `#define return return true ? false :` before vlibc's `<string.h>` (library file). (P: C++ meets `cerastes-unsupported_expression` at the shim's line 46 first, so c23 only) | vlibc/string_macro_return_after.c | L7 |
| vlibc/negative/string_macro_return_identity.c | c23, c++20 | the strict reading: `#define return return` (identity, keyword name), compiles in both languages | vlibc/string_macro_return_after.c | L6 |
| vlibc/negative/string_macro_while_src.c | c23 | a macro over vlibc's own source through `#include <../src/string.c>`: `#define while while` (`while` is in no annotation, so decision 0008's rule does not already refuse it) | vlibc/string_src.c | L8 |

**Dropped after the probe (P):** `string_macro_const.c` (`#define const` before vlibc's `<string.h>`): the old binary already refuses it
with `annotation_macro_changed` (the contracts' casts use `const`), so it is not this rule's pin. The same macro before `<stdio.h>`
(`macro_channel_keyword_const.c`) reaches Silicon on the old binary, so it is. Also not written, as the existing R4c refuses
them first (`string_src_macro_over_contract.c`, `reject_macro_false_before_stdlib.c`): a macro over an identifier of a
trusted contract (`__s`, `false`, `const`, the helper's name `__vlibc_bytes_equal`, `i`, `dest`).

**Not pinned: the command-line macro (z06).** `// verify-options: -D'putchar(c)=putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)'`
is accepted by the driver (`putchar` is not a reserved name), but the diagnostic has no position (design 3.3) and the harness
grammar has no way to expect one (`@ L<n>` or `@ <file>:L<n>` only; `FeDiag.where()` prints "(no position)"). Needs a decision
(question for the orchestrator, below). Also: the design's item 13 (`-D_GNU_SOURCE -D_FILE_OFFSET_BITS=64` as must-verify) cannot be
written: the driver refuses `-D` of a reserved name (`_` and a capital, `edg_args.cpp:is_reserved_identifier`), so the feature macros
are tested as source `#define`s.

## 2. Must-verify (each is the positive control of pins above, and has an error twin)

| File | Mode | What | Error twin |
|---|---|---|---|
| annotations/macro_channel_after_include.c | c23, c++20 | z01's macro defined AFTER `<stdio.h>`; own honest `lie`; accepted | negative/macro_channel_after_include_wrong.c (`f` claims `r == 1` where the injection used to make it true: `error postcondition` at the return, L20) |
| annotations/macro_channel_undef_before_include.c | c23, c++20 | z01's macro `#undef`'d BEFORE `<stdio.h>` (the repair the message names); accepted | the rejected pins macro_channel_stdio_body.c and macro_channel_user_header.c (the `#undef` moved / the macro live) |
| annotations/macro_channel_feature_gnu_source.c | c23, c++20 | `#ifndef _GNU_SOURCE / #define _GNU_SOURCE 1`, then `<stdio.h>`, `<stdlib.h>`, vlibc's `<string.h>`; `abort()` ends x > 5 (P: in C++ the compiler predefines `_GNU_SOURCE`, so an unguarded `#define` would be refused by R4c as a predefined macro; the guard makes the C run the one that defines it) | negative/macro_channel_feature_gnu_source_wrong.c (`x <= 4`, `error postcondition` L21) |
| annotations/macro_channel_feature_posix.c | c23, c++20 | `_POSIX_C_SOURCE 200809L` (guarded) | ..._posix_wrong.c (L20) |
| annotations/macro_channel_feature_file_offset.c | c23, c++20 | `_FILE_OFFSET_BITS 64` (guarded) | ..._file_offset_wrong.c (L20) |
| annotations/macro_channel_feature_libcxx.cpp | c++20 | `#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_NONE` before `<array>` (every use in the pinned libc++ is in a directive, the continued `#if` of `__config:175` included) | negative/macro_channel_feature_libcxx_wrong.cpp (`2 * x + 1`, L14) |
| vlibc/string_macro_return_after.c | c23, c++20 | m04's macro defined AFTER vlibc's `<string.h>` (never expanded); the memcpy port verifies | vlibc/negative/string_macro_return_after_wrong.c (`'?'`, `error check` L16) |
| tests/scalar/assert_ndebug.c (existing, not touched) | c23, c++20 | `#define NDEBUG` before `<assert.h>`: the NDEBUG control (design item 14); assert.h only `#ifdef`s it | its existing twins |

Documentation examples (rule h; the entry's text is the orchestrator's): `doc/modules/ROOT/examples/verifying/macro_in_system_file_rejected.c`
(`rejected ... @ L11`, c23 and c++20, derived from macro_channel_keyword_const.c) and `macro_in_system_file_fixed.c`
(verified, native-ok, the same program with the `#define` after the include: its twin). Both reach Silicon on the old binary in both modes.
They sit in the verifying examples (as `pp_counter_rejected.c`), a DUAL_MODE_DIRS directory; a page must `include::` them (an orphan check, if any, passes only
then). `error-messages.adoc`'s rule h wants an `error` example per driver CATEGORY only: this tag is a rejection, so rule h's per-category check is not
touched; the verifying page's rejection list ("Preprocessor") is where `pp_counter_rejected.c` is included.

## 3. Rows and survivors (Silicon mutation check)

The rule is a refusal before the Viper is written (the last gate, design 3.2): it emits no check row, so `viper_mutate.py`
has no survivor of this part to close; the one-sided behaviours are covered by the pairs above (a pin and its accepted twin
for each of: the macro defined after, `#undef`'d before, a feature macro in a directive, and a macro over the same name in
a user header).

## 4. Not written (and why)

- the directive classifier's shapes (`# if`, a `\` continuation, a comment before the `#`, `#elif`, `#ifdef`, `#define`
  line): the design makes it a driver self-test over a temporary header (the encoder's file); no source program can put such a line in a
  system header. `_LIBCPP_HARDENING_MODE`'s continued `#if` is covered by `macro_channel_feature_libcxx.cpp`.
- a pin for `_FORTIFY_SOURCE`: `string_reject_fortified.c` exists (its own error; the macro is only in directive/`#warning` lines).
- a `#include`/`#line`/`#pragma`/`#define`-line use (not exempt): needs a system header that invokes a user macro in such a line; none looked for beyond the design's survey [I].

## 5. Update after frozen/m (test-mutator-9, report 2)

- Confirmed on `frozen/m` (hook, no Silicon): all 27 rejected runs give the tag at the pre-registered line (the user-header pin at `tests/annotations/headers/macro_channel_inject.h:L5`); every positive and error twin reaches Silicon (no over-refusal). No expect line needed a correction.
- Nested: `macro_channel_nested.c` (`__nothrow__`) is refused at cdefs.h:79 as pre-registered; added `macro_channel_nested_attribute.c` (`#define __attribute__(x)`, c23 and c++20; cdefs.h:79 and :555), the builder's shape.
- Doc pair changed on the orchestrator's word: `macro_in_system_file_fixed.c` is the rejected program with the `#define const` line deleted (no keyword-named macro defined anywhere in doc/).
- The "defined after the include" control with a keyword (`return`) became `COPY_SIZE` (non-keyword, used by the program) in `tests/vlibc/string_macro_return_after.c` and its twin `..._wrong.c` (the keyword macro stays only in the pins, before the include); `tests/annotations/macro_channel_after_include.c` keeps `putchar`.
- The `-D` branch: `MacroChannelCommandLineTests` in `scripts/test_run_tests.py` (real driver, hook, no Silicon): a `-D` `putchar` macro expanded in `<stdio.h>` is refused with the tag and "(defined on the command line)", no position (twin: the same option with `#undef putchar` before the include is accepted); `-DLIMIT=1` used only in the own file is accepted (twin: plus `-Dconst=` refused); without any `-D` the program is a front-end error, not the tag.
