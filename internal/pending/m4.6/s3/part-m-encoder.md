# Part M (question 624): the macro channel into system-file and library-file positions. Design (edg-backend-m, 2026-12-16)

Design only: nothing under `src/`, `tests/`, `scripts/`, `doc/` was edited, `build/cmake` was not touched. [R] = read in code or
output produced this session (command or file:line given); [I] = inferred. Probes and outputs: `build/m4.6/s3/edg-backend-m/`.
Binaries used: `build/m4.6/s3/base/bin` (= `main`) and `build/m4.6/s3/frozen/v1d` (V1), through `cerastes-fe.sh --il_display`
and the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, no Silicon); no Silicon run was needed.

## 0. Outcome

**Can the back end see that tokens at a system or library position came from a program macro? Yes, with no change to EDG's
source, in two layers.**

1. **Today, for the tokens that reach the IL with a position** [R]: `a_source_position.orig_seq/orig_column`
   (`basics.h:896-923`, `FULLY_RESOLVED_MACRO_POSITIONS`, on in `cmake/EdgFrontEnd.cmake:74`) give where the token's text was
   written, while `seq/column` stay at the top-level invocation. In `z01_stdio_inject.c` the injected `lie` has
   `decl_position.seq: 4222` (stdio.h) and `decl_position.orig_seq: 358` (the program's `#define` line)
   (`edg-backend-m/z01.il:14028-14037`). It sees **nothing for erased tokens** [R]: `#define __nonnull(x)` before `<stdio.h>`
   removes 54 `nonnull` attributes from the IL and leaves no node whose origin is in the program
   (`d00.il` vs `d01.il`: 54 vs 0 `kind: nonnull`, no `orig_seq` in 357-361). So the origin of positioned tokens is a partial
   test, not a positive identification.
2. **Complete, with one configuration macro**: `MACRO_INVOCATION_TREE_IN_IL=1` in `edg_config` (our `cmake/EdgFrontEnd.cmake`; a
   documented EDG configuration option, `third_party/edg/doc/source/lex_pp.rst:1820-1882`, `il.rst:3160-3185`; its
   prerequisites `RECORD_MACROS_IN_IL` and `FULLY_RESOLVED_MACRO_POSITIONS` are already set, `basics.h:833-841`). The IL then
   holds one `a_macro_invocation_record` per macro invocation actually performed (`il_def.h:17505-17547`): the invoked macro
   (`assoc_macro`, an `a_macro` with `decl_position`, `is_predefined`, `is_command_line_definition`, `is_undef`), the parent
   invocation, and `start`, the original position of the macro name (`macro.c:1237-1287`: `start.seq = macro_name_pos->orig_seq`).
   The records are made for every real call, object-like and function-like, in code and in directives, empty expansions
   included (`macro.c:6547-6556`, `:6608-6616`; a canceled call is reverted, `:7386`, `:8302`), and reach the back end through
   `il_header.root_macro_invocation_record_block` (`il_def.h:19071-19090`, set by `fe_wrapup`, `fe_wrapup.c:787-791`, before
   `back_end()`, `cfe.c:142-170`). **Status: [I] not built or run**: rule 4 of the session allows builds only of `build/cmake`, which I
   was told not to rebuild. Step 1 of the work is the probe build that settles it (section 3.5).

**This is not the plan's EDG stop**: no EDG source line changes. It is a change of the cerastes EDG configuration (like
`FULLY_RESOLVED_MACRO_POSITIONS` in M2), which rebuilds every TU that includes EDG headers (the IL layout gains
`macro_context` in `a_source_position`). The orchestrator decides whether that needs the owner (my reading: no; question A below).

**The rule, in one sentence:** the unit is refused when a macro defined by the program (in a verified file, or on the
command line) is invoked from the text of a system file, a library file or `<cerastes.h>`, unless that invocation is in an `#if` or
`#elif` directive's expression; the refusal is one new diagnostic at the program's `#define`, reported last (only when no other
diagnostic was reported) so that no existing rejection pin changes.

**Reach (measured by a static survey, section 4): no existing must-verify test or doc example is touched**; the only programs whose
macros are live over a protected text are 9 rejection pins that already carry another error, which the last-gate placement keeps
exactly as they are. The real reach is confirmed by regenerating the Viper of the whole suite after the build (byte-identical
expected).

## 1. What the back end can see (evidence)

Reproduce from `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`:

| Fact | Evidence |
|---|---|
| **The channel is real, on `main`, in C23 and C++20, and on the command line.** | [R] `base/bin/cerastes verify <f> --keep-vpr=<v> --cerastes_verify_selftest=silicon_timeout`: `z01_stdio_inject.c` (`--std=c23`, `z01_stdio_inject.vpr:19-20`) and `z01_stdio_inject.cpp` (`--std=c++20`, `z01cpp.vpr:19-20`) emit `// cerastes:trusted-contract trusted, never verified: declared in a system file` over `method f_lie__1` (no body). `z06_cmdline.c` with `"-Dputchar(c)=putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)"` and a program that only includes `<stdio.h>` (`z06.vpr:19-20`): the same. The driver's `-D` refusals (`edg_args.cpp:macro_refusal`) are by reserved-name syntax and the `CERASTES_` list, so `putchar` passes. |
| **The rewrite of vlibc's trusted contract is real.** | [R] `frozen/v1d/cerastes verify m04_return_macro_direct.c`: `m04.vpr:29-52`: the `__vlibc_bytes_equal` pure function body starts `true ? false : (...)`; its `ensures` carry the same rewrite. The shim is a library file (`is_library_file`), verified by path, so the macro rewrites a trusted meaning there. |
| **Positioned tokens carry their origin.** | [R] `z01.il:14028-14037` (above). Every a_source_position of a declaration, a statement, an expression and an attribute carries `orig_*`; il-inventory P46b (`internal/il-inventory.md:4152-4180`) already measured it for annotation nodes. |
| **Erased tokens carry nothing.** | [R] `d01_delete.c`, section 0. |
| **Macro definitions are in the IL, invocations are not.** | [R] `RECORD_MACROS_IN_IL=1` only (`EdgFrontEnd.cmake:59`): `iek_macro` entries (`#define`/`#undef` with position, `text`, `is_predefined`, `is_command_line_definition`; `annotation_checks.cpp:1798-1925`, R4c). `z01.il:39770-39787` shows the program's `#define putchar(c)` entry. `grep -c macro_context z01.il` = 0: no invocation records. |
| **`macro_context` and the tree exist under the flag.** | [R] docs and code cited in section 0; `error.c:5588-5640` uses the records only for `--macro_positions_in_diagnostics` (default FALSE, `host_envir.h:488-491`), so no diagnostic text changes. |
| **Directive expansions get records too.** | [R] `macro_invocation` is the one path (`macro.c:6547`, `:6608`); `#if` evaluation calls it with `in_pp_if_expression` set (`macro.c:6376`, `:6417-6436`). The record has no directive flag. |

**No EDG source change is needed for the rule below.** An EDG change would be needed only to avoid reading the header's line text
(a flag `in_directive` in the invocation record, set from `in_preprocessing_directive`, `macro.c:11069`); I do not propose it
(section 2.4).

## 2. The rule

### 2.1 Statement (positive identification)

Let a file be **protected** when cerastes reads its text as what the file says, not as the program's: a system file (by path,
`seq_is_in_system_file`, `render.cpp:142`: in verify mode "not a verified file" by canonical path, which includes the exact
`<cerastes.h>`), or a library file (`seq_in_library_file`, `il_query.cpp:153`; decision 0046 item 3). (V2 adds vlibc's own
source files when the self-test option makes them verified: question D.)

A macro is **program-defined** when its `a_macro` is not predefined (`is_predefined`) and (it is a command-line definition other
than the driver's own `__CERASTES__` (`src/driver/main.cpp:47`), or its `decl_position` lies in a verified, non-library file, or it has no
position: fail closed).

For each invocation record `r` (skip placeholders: `assoc_macro == NULL`):

- `r` is **a violation** when `assoc_macro(r)` is program-defined and `r.start.seq` lies in a protected file, unless
- `r` is **exempt** when its root (follow `parent_macro_index` to the record whose parent is `NO_PARENT_MACRO_INVOCATION`) has
  `start` in a protected file at a line that belongs to a `#if` or `#elif` directive (section 2.4).

The unit is refused when there is a violation. One diagnostic per program-defined macro (the first violation by record index).

**Why this is complete [I, given layer 2]:** a token that reaches any position of a protected file is either the file's own text
(never produced by a macro), or produced by a macro whose invocation text is in that file or in the replacement list of a macro
that is. Every such macro is an invocation record with `start` in a protected file (the original position of the name: the file's
text, or a `#define` line of the file), and the rule refuses the program-defined ones. This includes erased tokens, a macro that
renames, a macro named like a keyword (`return`, `if`, `const`) and a macro named like a library function or type. The only
other way to change what a protected file says is not a macro (`#line` and `#pragma GCC system_header`, refused by 0011 item 4;
a header found earlier through `-I` is a verified file by path; a symbolic link or `..` is resolved by `canonical_path`; the
file's bytes changing on disk, out of scope).

**Strict, as the owner wants:** the program is undefined in C23 7.1.2 and 7.1.3 (a macro named like a keyword, or like a
reserved identifier or a library name whose header is included, before the header). Refused too: a program macro named by a
system macro's replacement list (the nested record has `start` at the system `#define` line), and a command-line macro
(`-DNAME=...`; there is no position, so the message names the option).

### 2.2 One check covers every rule that reads a position as authorship

[R] each rule below decides by the file of `seq` (the position of the invocation), not by `orig_seq`:

| Rule | Where | Why one check covers it |
|---|---|---|
| Trust of system-file bodies and contracts (0011 item 5): body dropped, contract kept, tag "declared in a system file" | `encode.cpp:8908`, `in_verified_file(decl_position)` | the injected declaration is the channel of z01/z05/m09/m10 |
| Specification-marker check | `annotation_checks.cpp:2676-2695` (`decl.in_system`, `where.in_system`) | a marker injected by a macro takes the system position |
| `restrict` from a non-program declaration | `encode.cpp:5713-5740`, `written_by_program` (`:28180`: `in_verified_file && !in_library_file`) | a program `restrict` injected at a system position reads as the platform's |
| Library-contract identity (`library_callee_ok`, `declared_in_cerastes_header`) | `encode.cpp:19155-19160`, `:23830-23872` | identity is the position's path; an injected declaration inherits it |
| vlibc source path rule (0075 item 15) | `verify_config.cpp:is_vlibc_source_file` | by path |
| `<cerastes.h>` recognition | `verify_config().cerastes_header`, by path | a macro invoked from its text is refused like a system header's |
| `ghost_in_system_file`, `declared_in_system`, `in_system` of `resolve` | `annotation_checks.cpp:3907`, `encode.cpp:14536`, `render.cpp:168` | same predicate |

The check therefore establishes the invariant they all assume: *a token at a protected position is the protected file's own, or
a system macro's, never the program's.* No rule needs its own origin test. (Not covered, and not this channel: the existing
pins of R4c/R4d/R10 stay as they are: they refuse earlier, and the new check is silent behind them.)

### 2.3 C++, spellings, `_Pragma`

- **C++:** libc++ and the glibc headers it wraps are preprocessed identically; z01 in `--std=c++20` shows the same channel
  (`z01cpp.vpr`). Template instantiation does not expand macros again. The check is mode-independent.
- **Spellings:** `__VA_OPT__`, `#`/`##`, digraph pastes, a name formed by pasting: the record is made when the formed name is
  invoked, with `start` the original position of the name token (`macro.c:5949`); for a pasted name that is the position of its first
  piece [I], which is in the file whose text or `#define` line pasted it, so the rule applies to it as to any name. `pp_scan`'s
  fixpoint (record 0074 item 18) is not needed here: this rule observes the expansion instead of predicting identifiers.
- **`_Pragma`:** a program macro holding `_Pragma(...)` that is invoked from protected text is a violation like any other. A
  `_Pragma` executed in the program's own text is the existing R4d (`preprocessor_state_change`), untouched. The refusal of
  `#pragma GCC system_header` (0011 item 4) stays.
- **Predefined macros** (`__SIZE_TYPE__`, `__INT_MAX__`, `true`/`false` of C23, `__has_cpp_attribute`) are not program-defined and not
  refused; R4c already refuses a program's `#define`/`#undef` of one outside `<cerastes.h>` (`annotation_checks.cpp:1825-1918`).

### 2.4 The directive exemption (a macro used only in a system header's `#if`)

Feature-test macros are meant to be defined by programs (`_GNU_SOURCE`, `_POSIX_C_SOURCE 200809L`, `_FILE_OFFSET_BITS 64`,
`_FORTIFY_SOURCE`, `NDEBUG`, `_LIBCPP_HARDENING_MODE`), and glibc expands them in `#if`s (`features.h`: `#if (_POSIX_C_SOURCE - 0) >=
200809L`). `#ifdef` and `defined X` expand nothing and need no exemption.

An invocation whose root starts in a protected file at a physical line that, after joining backslash continuations upward to the
logical line's first physical line, begins (after blanks) with `#`, then blanks, then `if` or `elif`, is exempt. Read from the file's
bytes (`physical_file(seq)->full_name`; precedent: `annotation_checks.cpp:1409`, `:1510`, `:2419`, `encode.cpp:4746`); one cache per
file. **Fail closed:** anything else (a comment before the `#`, a block comment that spans a continuation, an unreadable file, a line
beyond the end of the file) is not exempt, so the program is refused, never accepted wrongly. glibc, the macOS SDK and libc++ write
their conditionals in the plain form [I; the survey shows no counter-example in the Linux headers, section 4]. A macro used in an
`#include`, `#line`, `#pragma` or `#define` line of a protected file is not exempt. If the reading proves fragile, the alternative
is the EDG addition above (`in_directive` in the record, a one-field fork change; the stop rule).

Not exempt and refused: a program macro that the protected text invokes in code (`putchar`, `return`, `__s` as a parameter name,
`false` in vlibc's contract text, `static_assert` in `CERASTES_LEMMA_ANCHOR_`).

## 3. Where it hooks

### 3.1 The pass

New `src/backend/macro_channel.cpp` + `.h` (about 190 lines): `bool find_program_macro_in_protected_text()` computed over
`il_header.root_macro_invocation_record_block` (`set_macro_inv_record_ptr_to_index`, `il_def.h:17604`), with the protected and
program-defined predicates of 2.1 (reusing `seq_is_in_system_file`, `seq_in_library_file`, `physical_file`, `canonical_path`), the
directive classifier of 2.4 (about 70 lines), and the report. The macro list needs no walk: `assoc_macro` is the entry.

### 3.2 Placement: the last gate

`back_end.cpp:36-47` runs `check_annotations()` and calls `verify_encode()` only when `reported_count() == 0`. The pass is
called from `verify_encode()` (`encode.cpp:42789`) **after `enc.run(...)`**: `if (reported_count() == 0U && macro channel violation)`
report and return before `vir::check_program` and `viper::emit`; computed before the encoder so a cost is paid once, **reported
only when nothing else was reported**. Reasons: (a) it is a soundness gate on what is about to be emitted, so it belongs just
before emission; (b) the existing rejection pins (section 4) expect exactly one error each (`tests/README.md:71`, `:295`, the
multiset rule) and invariant 1 forbids editing them; their programs already carry the R4c/R10 error, so the new check stays silent;
(c) nothing is lost: a program that is refused for another reason is refused. Cost: after a user fixes the first error, the
second run reports this one. `--cerastes_walk` and front-end-only runs are not affected (verify mode only, `verify_config().on`).

### 3.3 The diagnostic

`diagnostics.def`, after `line_directive_in_verify` (`:136`), tag `program_macro_in_system_file`:

```
CERASTES_DIAG(program_macro_in_system_file, error,
              "the macro \"%s\" (%s) is expanded inside \"%s\" at line %s, a file that cerastes trusts for what it says: a macro of the program cannot change a system header or a library header (decision 0011 item 4)")
```

Arguments: the name; "defined here" or "defined on the command line with -D"; the protected file's display name; its line. Position
(invariant 7): the macro's `#define` line in the program (`decl_position`; for a command-line macro no position, as R4c's
message, so the line is the driver's usual "no position"); one per macro. The user's repair: define the macro after the include,
under another name, or `#undef` it before the header.

### 3.4 Size

~190 lines new source, ~10 in `verify_encode`/`back_end`, 3 in `diagnostics.def`, 2 in `cmake/EdgFrontEnd.cmake` (the define with a comment),
1 in `src/backend/CMakeLists.txt`; the documentation: decision 0011 amendment (6), a paragraph in `verifying.adoc` and an
`error-messages` entry with its example file (rule h of `tests/README.md:1104`, `doc/.../examples/annotations/errors/`);
`internal/il-inventory.md` section (the record and its fields, the probe).

### 3.5 Step 1 of the build: the probe (not run by me)

Before any rule code: add the define, rebuild under `flock build/m4.6/build.lock cmake --build build/cmake` (a full EDG rebuild),
and print the records for `z01_stdio_inject.c`, `d01_delete.c` and `m04_return_macro_direct.c` (a 15-line walker print or
`--il_display` if it prints `macro_context` and the tree: `il_display.c:6870-6942`, `:8682-8692`). Expected [I]: a record for
`putchar` with `start` in stdio.h and `assoc_macro` = the program's `#define` (line 2); a record for `__nonnull` likewise; one for `return`
with `start` in vlibc's `string.h`. Also settle: (i) a macro redefined after `#undef` has its own `a_macro` in `assoc_macro`; (ii)
the position of a pasted name's `start`; (iii) whether the invocations of `__has_include` and the special predefined macros appear
(they are `is_predefined`, so harmless); (iv) `scripts/walker_oracle.py` (it parses `il_display` position lines) and the walker
goldens survive the new `position.macro_context` lines; (v) build time and IL size on a libc++ TU (`<regex>`, `<iostream>`).
**If the flag fails (a build break, a wrong record, an unacceptable cost), the fallback F1** is the positioned-token check of layer 1
at the one place all the rules above read positions (`resolve()`/`in_verified_file()`: a position at a protected seq whose `orig` is in
a verified file or on the command line is a violation), plus a refusal of any program macro named like a C/C++ keyword (C23 7.1.2) at its
`#define`; it leaves erasing macros (`#define __nonnull(x)`) and the nameless token kinds (`const`, `static`, punctuation) unrefused: a documented, not a
sound, residual, and the owner's call (the history of the preprocessor channel, 0074 item 18, five audit rounds of a scan that
stayed an approximation, is the reason I do not recommend F1 as the rule).

## 4. Reach

**Method [R]:** `build/m4.6/s3/edg-backend-m/reach.py` (order-blind: every macro name a test defines) and `reach2.py` (names live before the
file's last `#include`); `reach3.py` marks each hit line `BODY` (inside a `#define` of the protected file) or `CODE`. For each file of `tests/` and
`doc/` with a `#define` (or a `verify-options: -D`), the include closure comes from `clang -E -H` in the file's mode (C23, C++20; `-I include -I
<vlibc>/include`), keeping the protected files (`/usr/include`, the LLVM and GCC include directories, `<cerastes.h>`, vlibc); a name counts if it occurs as a word
on a line that is not `#if/#ifdef/#ifndef/#elif/#undef` (a name defined after the include can still be invoked from a protected macro's body, so the order-blind
scan is the one to read for `BODY` hits; a `CODE` hit needs the name live before the include). Outputs: `reach.out` (404 raw hits), `reach2.out` (144), `reach3.out`.

**Result [R]:** after dropping hits that are comments, `#warning` text, macro parameter names (`CALL`, `min`, `__s` in glibc's `__glibc_*` macros: a parameter is no
invocation) and template parameters of `<cerastes.h>` (`F`), the hits are all in **rejection tests that already carry another error**:
- `tests/annotations/negative/macro_define_cerastes_before.cpp`, `macro_define_requires_before.cpp`, `macro_define_must_init_before.cpp`,
  `macro_define_cerastes_h_before.cpp` (R4c, `annotation_macro_changed`);
- `tests/vlibc/negative/reject_macro_false_before_stdlib.c` (`false`, R4c), `string_src_macro_over_contract.c` (`__s` as a parameter name in vlibc's and glibc's
  declarations: R4c in V2's design), `string_reject_fortified.c` (`_FORTIFY_SOURCE` and `__OPTIMIZE__`: only in `#warning` and directive lines, so exempt;
  its own error is `annotation_reserved_library`);
- `tests/annotations/negative/lemma_reject_unanchored_define_static_assert.c` and `_cpp.cpp` (`static_assert` is defined after the include, but
  `<cerastes.h>:336,341` `CERASTES_LEMMA_ANCHOR_`'s replacement list invokes it, so the nested record has `start` in `<cerastes.h>` and a program-defined macro: **a
  violation of the new rule**, silent behind the existing `ghost` error under the last-gate placement);
- `tests/scalar/assert_ndebug.c` (`NDEBUG` occurs only in comments of `assert.h`; `#ifdef NDEBUG` expands nothing): not a violation.

So **no existing `verified` test or doc example is reached** [R for the survey, I for its completeness: it covers files, not the
embedded programs of `src/driver/selftest.cpp` (no `#define`, `grep -c`) and `scripts/testdata/library_fixture/` (headers define
their own guard and `LIB_*` macros, which are library-defined, hence not program-defined)]. **Expected regeneration:** byte-identical
Viper and map for every existing program (`scripts/regen_vpr.py` over the suite versus `build/m4.6/s3/base/vpr`, `scripts/vprdiff.py`),
and every rejection pin keeps its exact expectation (the nine above); the walker listings are unchanged
(verify mode only). **`build/m4.6/s3/base/vpr` has no file with the trust tag "declared in a system file" for a program-injected
declaration** (the briefing's fact; the tag occurs for `<stdio.h>`'s real declarations, which are not program macros).

**Cost to a user [I]:** a program that defines, before a system include, a macro that a system or library header invokes in code: refused
(`#define min(a,b)` before libc++'s `<algorithm>` is undefined by the standard and libc++ `#undef`s it first, `__undef_macros`, which is a
system `#undef`, not an invocation; a user `_LIBCPP_ABI_NAMESPACE` or `_LIBCPP_ASSERTION_HANDLER` would be refused; verify at step 1).

## 5. The tests it needs

Pin names are suggestions (test owner decides); each `// expect:` after the first run only with the reason (question 160). `mode:
c23, c++20` where the header exists in both.

Must-fail (`rejected cerastes-program_macro_in_system_file @ <the #define line>`):
1. `tests/preprocessor/negative/macro_inject_stdio_body.c/.cpp`: z01 (contract and body injected in `putchar`'s declaration). `<cstdio>` for C++.
2. `.../macro_inject_stdio_body_contract_own.c`: z05 (contract in the program, only the body injected: the briefing's second shape).
3. `.../macro_inject_decl_only.c`: z03 (a declaration injected and defined nowhere: today the documented one-unit assumption; now refused at the
   injection).
4. `.../macro_inject_abs_path_string.c`: m09 and m10 through `#include "/usr/include/string.h"` (platform: linux; precedent `pp_system_abs_path.c`).
5. `tests/vlibc/negative/string_macro_return.c`: m04, `#define return return true ? false :` before vlibc's `<string.h>` (a library file), and
   a twin that replaces `return` by a function-like macro with a program-defined body.
6. `.../macro_inject_cmdline.c`: z06 through `// verify-options: -D'putchar(c)=...'`.
7. `.../macro_erase_nonnull.c`: `#define __nonnull(x)` before `<stdio.h>` (erased tokens; a refusal only the invocation tree gives).
8. `.../macro_keyword_const.c`: `#define const` before `<string.h>` (an object-like empty macro named like a keyword).
9. a library-file case: a program macro over a macro of a library header of the library fixture (`scripts/testdata/library_fixture/include/lib_macro_ok.h`'s
   `LIB_FIXTURE_LIMIT` defined first by the program, then the header's use of it in its contract), through the existing library-fixture self-test option.
10. a nested case: a program macro named in a system macro's replacement list (`#define __GNUC_MINOR__`? is predefined, refused by R4c; use `#define __glibc_unlikely(x) ...`
    before `<string.h>`'s users, probed at step 1).
11. the reverse placement: a rejection pin that the existing R4c pins keep their single error (they are the existing tests; no new file).

Must-verify (positive and silent; each with a body that proves the program is really checked):
12. `.../macro_feature_gnu_source.c/.cpp`: `#define _GNU_SOURCE` and `#define _POSIX_C_SOURCE 200809L` before `<stdio.h>`, `<stdlib.h>`, `<string.h>`; a function that verifies.
13. `.../macro_feature_cmdline.c`: `-D_GNU_SOURCE -D_FILE_OFFSET_BITS=64`.
14. `.../macro_ndebug_assert.c`: `#define NDEBUG` before `<assert.h>` (exists as `tests/scalar/assert_ndebug.c`: reuse as the control; no new file).
15. `.../macro_after_include.c/.cpp`: program macros defined after every include and used in contracts and bodies; and a macro defined before the includes that
    no protected file names.
16. `.../macro_undef_before_include.c`: the repair the message names (`#define putchar ...` then `#undef` before the header).
17. C++ `macro_cxx_feature_libcxx.cpp`: `-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG` before `<vector>` (a directive-only use; verify at step 1 that it is).

Plus: a `cerastes-fe`/walker run of one existing program shows no change (the check is verify-only); `scripts/test_run_tests.py` unchanged; the
self-test of the directive classifier (a small `src/driver/selftest.cpp` case over a temporary header: plain `#if`, `# if`, a `\` continuation, a
comment before `#`, `#elif`, `#ifdef`, `#define` line) is the unit test of 2.4, since it is the one piece of text reading.

## 6. Record text proposed for decision 0011 (amends items 4 and 5)

> **Item 4a (amendment, M4.6 session 3; question 624).** What cerastes reads at a position in a system file, a library file or `<cerastes.h>`
> is that file's own text. A macro defined by the program (in a verified file, or on the command line) that is invoked from the text of such a file
> (the text itself, or the replacement list of a macro that file defines) rewrites the file and, because items 4 and 5 trust positions, made a wrong
> program verify (a function with a trusted contract and a dropped body injected through `#define putchar(c) putchar(c); int lie(int x) ... extern
> int putchar(c)` before `<stdio.h>`; `#define return return true ? false :` before vlibc's `<string.h>`). Such a program is undefined in C23 (7.1.2
> keywords; 7.1.3 reserved identifiers and library names) and is refused: `program_macro_in_system_file`, at the program's `#define` (or at none, for a
> `-D` macro), reported only when no other diagnostic was, once per macro. **Decided from the front end's macro invocation records**
> (`MACRO_INVOCATION_TREE_IN_IL`, which `edg_config` sets from this amendment): an invocation record whose macro is program-defined and whose name's
> original position is in a protected file is a violation; positions of tokens (`orig_seq`) cannot decide it alone, because an erased token leaves none.
> **Exemption:** an invocation whose outermost invocation lies in an `#if` or `#elif` directive of a protected file (feature-test macros such as
> `_GNU_SOURCE`, `_POSIX_C_SOURCE`, `_FORTIFY_SOURCE`, `NDEBUG`, `_LIBCPP_HARDENING_MODE`); the directive is recognised from the file's own line
> (continuations joined), and any other shape is not exempt (fail closed). Predefined macros are not program-defined. **Item 5** gains: a function in a
> system file is used only through its contract because no program token can reach that file's positions (4a), not because of where its tokens are
> found. Not covered, as before: a file changed on disk between the front end's read and ours; `#line`, linemarkers and `#pragma GCC system_header`
> (item 4); a user header named like a system one (decided by path).

## 7. Open questions for the orchestrator (each with what I would do)

A. **Is the configuration macro the EDG stop?** I would say no (it is `edg_config`, our file; precedent `FULLY_RESOLVED_MACRO_POSITIONS` in M2, 0002's
   amendment), and proceed to the probe build at GO-M. It does rebuild every EDG object and every TU that includes EDG headers (layout), so it
   must be the first change and frozen before the other agents test.
B. **Last gate or first?** I would take the last gate (3.2): it leaves every existing rejection pin unchanged; the cost is one extra run after the first
   fix.
C. **Strictness:** I would refuse a program macro named by a system macro's body (not only by the header's text) and command-line macros, the strict
   reading the owner asked for; the survey finds no existing program that either affects.
D. **V2:** vlibc's own sources (the self-test option makes them verified files) must be protected too, or a program macro rewrites the body verified
   against the contract. The pass takes the protected set from `verify_config()`; V2 adds `vlibc_source_dirs` to it. Not designed further here.
E. **The probe's outcome decides the fallback:** if the flag fails, ask the owner before F1 (3.5), since F1 is not positive identification.

## 8. Commands run (all from the worktree)

`base/bin/cerastes-fe.sh --c23 --il_display edg-backend-m/z01_stdio_inject.c` (z01.il); the same with `d00_plain.c`, `d01_delete.c`;
`frozen/v1d/cerastes-fe.sh --c23 --il_display m04...` (m04.il; the shim is reached only by `cerastes verify`, so the evidence is the Viper);
`base/bin/cerastes verify <f> --std=c23|c++20 --keep-vpr=<v> --cerastes_verify_selftest=silicon_timeout` for z01 (c23, c++20), z05, m10, z06
(`-D`), and `frozen/v1d/cerastes verify` for m04; `python3 -I reach.py` and `reach2.py`. No Silicon run; no process of mine left (a
`java`/`z3` group seen once belonged to another agent's `tests/long` run).
