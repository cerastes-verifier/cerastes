# edg-backend-h report 1: question 838, library functions a compiler calls by itself

## Outcome
**Nothing existing changes** [R] (`frozen/fin`, c7b33450, against my binary, each over its own checkout; `edg-backend-h/{fin,new}`):
- Viper and maps: 31550 files in both, the one that differs is `.regen.lock`; 15774 expected and written on each side.
- VIR self-test: 5247 lowering and 1634 rejection cases, 0 problems, `diff -rq` of the outputs empty.
- `rejections.py`: 6058 runs, the two records identical (8513 lines). Rejection texts: 6058 runs, 0 differ.
- The 62 `rejected` tests and doc examples outside the four `negative/` directories (`edg-backend-h/others.py`, 116 runs): identical output.
My new tests are not part of that corpus. No existing test, doc example or vlibc source fixture changes: no STOP.

A definition in a verified file of a listed name, whose symbol is that name, is now refused at the definition (`unsupported_declaration`).
- Patch: `build/m4.7/s7/part-838.patch` (src/backend/encode.cpp only; `git apply --check` passes on W) [R].
- The src in the orchestrator's `refs/tmp/m4.7-s7-c838` equals my checkout's, and its eight test files equal mine [R].
- Tests (final, not in the patch): `build/m4.7/s7/edg-backend-h/tests/memory/{compiler_calls_near.c,compiler_calls_near.cpp}` and `negative/compiler_calls_{memmove,static,variable,wcslen}.c`, `negative/compiler_calls_near_wrong.{c,cpp}`.

## What the compilers call (gcc 16.0.1, clang 21.1.8; probes in `edg-backend-h/survey/`) [R]
Where the program names no library function:
- loops and copies: `memcpy`, `memmove`, `memset`, `strlen` (both), `wcslen` (clang);
- equality of a struct written as `operator== = default` (C++, clang): `memcmp`;
- Apple targets (clang `-target *-apple-macosx14`): `bzero`/`__bzero`, `memset_pattern16`.
In place of another library call: `puts putchar fputs fputc fwrite puts_unlocked putchar_unlocked fputs_unlocked fputc_unlocked fwrite_unlocked strcpy stpcpy strlen strncmp strcmp strchr memchr memrchr memcpy memmove memset bcmp strdup calloc malloc`.
Added in doubt (documented or same family, no call seen): the rest of `<string.h>` and `<wchar.h>` of C23, `wcpcpy wcpncpy`, `bcopy mempcpy stpncpy strnlen strndup rawmemchr`, `memset_pattern4/8`, `abort`.
The list is names, never a prefix. Against the briefing's family it adds `memrchr`, `memset_pattern*`, `wcpcpy`, `wcpncpy`, the `_unlocked` stdio names and `malloc`.
Not listed: math functions (compilers write them only for floating code, which is refused) [I]; `free`, `exit`, `_Exit`, `realloc` (no call of them was seen) [I].

## Binaries that are wrong [R] (`edg-backend-h/show/`)
- `static int memmove(int)` of C beside a shifting loop: clang -O2 runs it for the loop (exit 1). gcc did not (the types differ).
- `static void* calloc(..)` of C, a vlibc name that was no library routine for being `static`: gcc and clang -O2 call it for `malloc`+`memset`.
- `int memmove = 0;`: clang++ -O2 calls the variable's address, SIGSEGV. clang refuses it in C; gcc kept the loop.
- `wcslen` with fitting parameters: clang -O2 calls it (exit 1); gcc did not.

## The change
`compiler_may_call` (the list), `reject_compiler_called_definition` (routine: a body in a verified file, not a library file; variable: storage class not `extern`), both with `symbol_is_name`. Called after `check_reserved_library` (which `continue`s, so vlibc's refusals keep their text and are not doubled) and in the variable loop of `declaration_level_checks`.
Text: "a definition of the function|variable `N`, a name of the C library that gcc or clang may call by itself (for a loop or a copy, or in place of another library call): the compiled code would use this definition (rename it; M8)".

## Runs [R]
- Tests with the new binary, through `memrun`, 2 at a time (`edg-backend-h/runs/`): `compiler_calls_near.c` verified (4 functions, c23 and c++20); `near.cpp` verified (3); twins `error: check` at L40 (both modes) and L26; the four refused files print exactly their listed lines (13 runs, rerun on the final files).
- Headers: five `.c` files got `// mode: c23, c++20` (expected lines moved by one); `run_tests.py --check-headers` on a copy of my checkout with the new files (`edg-backend-h/hdr-co`): 13288 of 13288 ok, rc=0. `run_tests.py` otherwise not run (no share).
- Native: both positives compile with `-Wall -Wextra -Werror` and exit 0 (gcc 16, clang 21); `compiler_calls_memmove.c` exits 1 with clang -O2 in both modes; `compiler_calls_static.c` exits 1 with clang -O2.
- Old behaviour on the new tests: not run for them (`base-wt` is gone, so the frozen base cannot find its `<cerastes.h>`); the wrong program `orch/memmove/this.c` was verified at HEAD by the orchestrator.
- `scripts/format.sh --check`: conforms. `check.sh`, lint: not run.

## Decisions / notes for the orchestrator
1. Over-refusal (fail closed): in C++ a `static` or anonymous-namespace function of a listed name is refused too (`symbol_is_name`, because g++ does not mangle a `static` function of an `extern "C"` block). Variables with internal linkage are accepted. The briefing's "a C++ function of that name in a namespace is accepted" holds for external linkage.
2. The briefing says compare with `s7/base`: that base is from 13:25Z, before the session's commits, so I compared `frozen/fin` (c7b33450: the same src, tests and doc as HEAD when I started, `git diff` outside `internal/` empty) with my binary.
3. The doc sentence in your ref (`verifying.adoc`) says "a function"; the rule also refuses a variable of such a name (`int memmove = 0;`). "Nor may you define a function or a variable named as a function of the C library that a compiler calls by itself" would say both.
4. `noinline`/`used` are refused attributes, so the `static` test keeps its function alive by returning its address.

# Addendum: question 839 (the owner's (a), refuse, worded like memcpy) and Audit H

## Corrections from Audit H [R]
- "gcc did not (the types differ)" above is wrong: gcc 15.2.0 with `-O2 -fno-inline` runs the program's `memmove` (both `compiler_calls_memmove.c` and `_static.c` exit 1; gcc 16 exits 0). The same holds for the `static` bullet under "Binaries that are wrong".
- The report held `PROOF_PLACEHOLDER` under "Outcome" when the auditor first read it; it is filled since.
- First set: `edg-backend-h/tests/memory/negative/compiler_calls_wcslen.c` now has the shape of `show/wc2` (the loop is in `length`, with its contract): refused at L12 only; clang -O2 exits 1 in c23 and c++20.

## The second patch
`build/m4.7/s7/part-839.patch`, on `refs/tmp/m4.7-s7-c838` (9c257b5897), src/backend/encode.cpp only; applies with `git apply --cached --check`; `format.sh --check` conforms.
- `compiler_knows` (96 names, functions only): the audit's 49, its "Also add" names (`fork` and the `exec*` kept: gcc knows them and, under `--coverage`, calls its own wrappers in their place [I]), the `printf`/`scanf` family with `printf_unlocked` and `fprintf_unlocked`.
- `runtime_uses` (10, functions and variables): `btowc wctob pthread_once secure_getenv fflush stdin stdout stderr mcount getc` (`getc`: a glibc header definition calls it).
- `linker_defines` (2, functions and variables): `_end _edata`.
- Definitions only; a declaration without a body stays accepted (`tests/vlibc/abs_user_contract.cpp` and its twin, in the survey below).
- Texts, tag `unsupported_declaration` (the 838 text of the first table is unchanged):
  - "`abs` is a function of the C library: gcc and clang use the library's meaning in the place of a program's definition, so a program cannot define it (C23 7.1.3, POSIX): give yours another name"
  - "`stdout` is a name that the C library's headers, the C++ runtime or instrumented code use by themselves: they would reach a program's definition, so a program cannot define it (C23 7.1.3, POSIX): give yours another name"
  - "`_end` is a name that the linker defines: the linker's value would be used in the place of a program's definition, so a program cannot define it (C23 7.1.3): give yours another name"
  "POSIX" is added because `fork`, `index`, `execl` and others are POSIX's names, not C's.

## Source of the list: EDG's table is not used
`builtin_defs.h`'s common table could be `#include`d without an EDG edit, but it is the wrong list [R]: 1336 `__builtin_` names, among them `expect`, `trap`, `unreachable`, `add_overflow`, `constant_p`, `prefetch`, `launder` (a program's own `unreachable` would be refused), without `atoi strlcpy fopen stdout getc`, conditioned on the versions EDG emulates; its mark for a library name ('S') is used only for user builtins and `_` names (`sys_predef.c:1545`). The list is typed. Check: Audit H's `g/run.py` rerun (`edg-backend-h/builtins/`): of 263 non-libm names that the compilers report as built-in, the ones not listed and not floating are `_Exit exit free realloc`.

## Not added, for you to decide
`_Exit exit free realloc`: built-in names; the non-`static` `exit _Exit free` are vlibc's and refused already; `realloc`, and `static` ones of the four, stay accepted. My probes (`edg-backend-h/show/{ex,ex2,fr3,fr4,re,re2,re3,re4}.c`) gave no wrong binary with gcc 16 or clang 21. Adding them is four strings.
Variables of a `compiler_knows` name (`int index;`, `int abs;`) are accepted: no compiler reads a variable as a built-in [I]. One line changes it.
The C++ over-refusal (note 1 above) now covers these names too: a `static` `isdigit` or `abs` helper of a C or C++ file is refused.

## Tests of the second set (`edg-backend-h/tests839/memory/`, a set of their own) [R]
`compiler_knows_near.{c,cpp}` (verified) with `negative/compiler_knows_near_wrong.{c,cpp}`; `negative/compiler_knows_{abs,isalpha}.c`, `compiler_knows_toupper.cpp`, `runtime_name_stdout.c`, `linker_name_end.c`.
- The `frozen/c838` binary says `verified` to all five wrong programs; the new one refuses each at its listed line; positives verify, twins give `error: check`.
- Native: abs exits 1 (gcc, clang, C); isalpha 1 with clang (gcc -O2 in C exits 0); toupper 1 (g++, clang++, -O0 to -O2); `_end` 1 at -O0; `stdout` crashes with clang++. Positives: `-Wall -Wextra -Werror` clean, exit 0.
- `run_tests.py --check-headers` on a copy with both sets (`edg-backend-h/hdr-co`): 13297 of 13297 ok. `run_tests.py` otherwise, lint, `check.sh`: not run.

## Survey (second patch against the 838 build's output, `edg-backend-h/new`)
**Nothing existing changes** [R] (`edg-backend-h/new839`, over `q839-dev`, whose tree also holds the eight test files of the 838 commit):
- Viper and maps: every file of the 838 run is there and identical except `MANIFEST` and `.regen.lock`; the 12 added files are the 838 commit's own four verifiable tests. 15780 expected and written.
- VIR self-test: 0 problems, outputs identical. Rejections: the only new lines are the 838 commit's refused tests. Texts: 6058 runs both have, 0 differ (7 runs are the new files').
- The 62 `rejected` tests and doc examples outside the `negative/` directories: identical.
- `tests/vlibc/abs_user_contract.cpp` and its twin: Viper identical.

# Addendum 2: Re-read H2 (auditor-report-10)

## The patch
`build/m4.7/s7/part-839.patch`, written anew and whole against m4.7's head `5cfea18ca5` (src/backend/encode.cpp only; `git apply --cached --check` passes; `format.sh --check` conforms).
- `compiler_knows`: `realloc`, `fegetround` (98 names). `runtime_uses`: `_dl_audit_preinit _rtld_global _rtld_global_ro getenv _exit` (15).
- New rule `reject_definition_in_std`: a function body or a variable definition that the program writes where the outermost namespace is `std` (nested and inline namespaces, and classes in them). Types and declarations: as before. `n::std` is the program's own.
- Messages, read whole as printed (each followed by `is not supported by "cerastes verify" (decision 0012)`):
  - "a definition of `abs`, a function of the C library that gcc and clang know: they use the library's meaning in its place (C23 7.1.3, POSIX; give yours another name)"
  - "a definition of `getenv`, a name that the C library, its loader, the C++ runtime or instrumented code use by themselves: they would reach this definition (C23 7.1.3, POSIX; give yours another name)"
  - "a definition of `_end`, a name that the linker defines: its value would be used in the place of this definition (C23 7.1.3; give yours another name)"
  - "a definition of the variable `v` in namespace `std`, which C++ leaves to its library: a compiler can use its own meaning in its place ([namespace.std]; define it in another namespace)"
  - The 838 text of the first table is unchanged.

## A variable `_exit` [R]
The rule has it, but no test can reach it: every variable form I tried (C and C++, global, `static`, array, `extern "C"`, in a namespace with C linkage) is refused by the front end first ("declaration is incompatible with "void _exit(int)" (declared implicitly)"), by the `frozen/c839` binary too. The audit's note 7 says one was accepted; I did not find which form.

## Tests (`edg-backend-h/tests839/memory/`; new in this round)
`negative/compiler_knows_realloc.c`, `std_namespace_move.cpp`, `runtime_name_preinit.c`, `linker_name_end_function.c`; positive `std_namespace_near.cpp` with `negative/std_namespace_near_wrong.cpp`.
- [R] `frozen/c839` says `verified` to realloc, `std::move` and preinit; the new binary refuses each at its line. `linker_name_end_function.c` was refused by c839 already (it covers that path, note 8). All 24 runs of the set give their expected lines.
- [R] Native: realloc exits 1 with clang -O2 (gcc right); `std::move` exits 1 with g++ -O2 (clang++ does not compile it); preinit exits 1 everywhere; `_end(int)` crashes at -O0. The new positive is clean with `-Wall -Wextra -Werror` and exits 0.
- [R] `--check-headers` with all sets: 13303 of 13303 ok.

## Survey (against `edg-backend-h/new839`)
**Nothing existing changes, no STOP** [R] (`edg-backend-h/new839b`, over `q839b-dev`, whose tree holds the 839 commit's test files):
- Viper and maps: all 31562 files of the previous run are identical except `MANIFEST` and `.regen.lock`; the 12 added are the 839 commit's four verifiable tests. 15786 expected and written.
- VIR self-test: 5247 lowering and 1634 rejection cases, 0 problems, outputs identical.
- Rejections: the only new lines are the 839 commit's refused tests. `reject_realloc.c` and `reject_realloc_cast.c` report as before.
- Texts: 6065 runs both have; the 2 that differ are `compiler_calls_wcslen.c` in both modes, where the quoted source line changed with the corrected test file (same diagnostic).
- The 62 `rejected` tests and doc examples outside the `negative/` directories (116 runs): identical.
