# Question 667: a verified file's own text may not read a configuration macro the verifier and the native build define differently

Design only (edg-backend-667, M4.6 session 9; the owner's answer (a), `internal/questions.md` 667). Nothing under `src/`, `tests/`,
`scripts/`, `doc/`, `internal/` was edited; no Silicon ran. Marks: [R] read in code or produced by a command this session (the
command or file:line is named), [I] inferred. `S=$W/build/m4.6/s9`, `P=$S/667/probes` (every raw output named below is there).

## 0. Summary of the design

* **Rule.** In verify mode, an identifier in a closed list of **configuration macro names** (section 1) that appears in the
  program's own text, other than as the macro-name operand of `#define` or `#undef`, is refused: new tag
  **`config_macro_read`**, reported at the token, at the last gate (after the encoder, only when nothing else was reported), like
  decision 0011 item 4's `program_macro_in_system_file`. System headers keep reading every one of these names.
* **Two detectors, both positive identification:** D1, a token scan of the own files (the reader of the `__COUNTER__`/`_Pragma`
  channel, `pp_scan.cpp`, plus the same formable-name pool for names built by `##`); D2, the front end's macro invocation records:
  a record of a listed macro whose outermost invocation lies in own text (catches `__GNUC_PREREQ(4,0)`, `CAT(__EDG, __)`, `-DX=__EDG_VERSION__` with `#if X`).
  The records alone cannot do it: **EDG makes no record for `#ifdef`, `#ifndef`, `defined(...)`, `#elifdef`, or for a read of a name that is undefined**
  ([R] section 2.1) and `_FORTIFY_SOURCE`, `__OPTIMIZE__` are undefined on Linux under cerastes.
* **The set** is a closed list of exact names (88 in the recommended first build, section 1.5), in five groups (A to E), with two
  more groups (F feature-test macros, G instruction-set macros) that the owner may add later by adding names (no new mechanism).
* **The suite is clean** [R]: no test, doc example, vlibc source or header reads any listed name in own text. The only own-text mentions
  are `#define` operands (`string_reject_fortified.c`, the `macro_channel_*` tests), which the rule exempts, and three tests that name `__VERSION__`
  or `__has_cpp_attribute` and are refused already by an earlier rule (the last-gate position keeps them at that one error). **No `expect:` line changes, no flip.**
* **Cost for users:** a program cannot test `__GNUC__`, `__clang__`, `__has_builtin`, `_FORTIFY_SOURCE`, `__OPTIMIZE__`,
  `_LIBCPP_VERSION` and the like. The diagnostic tells the way out: test a macro of your own, defined with the same `-D` on the verifier's and the build's command line.
* **Questions to the owner** (section 7): include group E (`__has_*`) and the compiler-identity group D now? (recommended yes); groups F and G now or later? (recommended later).

## 1. Which macros

### 1.1 What was compared [R]

Probes under `$P` (commands in section 1.6). cerastes's configuration is the driver's own EDG command
(`$S/frozen/base/cerastes --cerastes_print_edg_command c23|c++20`: `--clang_version=210108`, EDG's scraped Clang-emulation macro file
`third_party/edg/bases/docker/dev-env/clang/lib_linux_x86_64/predefined_macros.txt`, the Clang 21 headers, libc++ for C++) run with
`--list_macros` over a header set (C: 21 C headers; C++: 28 library headers) and over an empty file. The natives: gcc-16 and clang-21 (the CI profile
`ubuntu-26.04`: `scripts/ci_toolchains.toml`: clang 21, gcc 16) at `-std=c23` / `-std=c++20` (the harness's `native_command`: `-Wall -Wextra -Werror`, no `-O`), at
`-O0 -O1 -O2 -O3 -Os -Og`, and a flag matrix of 68 further flags (sanitizers, `-fstack-protector*`, `-fPIE`, `-fcf-protection`, `-ffast-math`, `-Ofast`,
`-funsigned-char`, `-fno-exceptions`, `-fno-rtti`, `-march=native`, `-pthread`, `-fopenmp`, `-ffreestanding`, `-D_GNU_SOURCE`, `-DNDEBUG`, ...) to find the macros a build flag
changes (`$P/fm/`). macOS: [I] from `third_party/edg/bases/cmake-native/macos-arm/clang/lib_macos_arm64/predefined_macros.txt` ([R]: it holds `__apple_build_version__ 15000309`,
`__APPLE_CC__ 6000`, `__VERSION__ "Apple LLVM 15.0.0 ..."`, `__GNUC__ 4`, `__NO_INLINE__ 1`, and no `__OPTIMIZE__` or `_FORTIFY_SOURCE`) and the s7/s8 reports
(`internal/pending/m4.6/s7/mac/edg-backend-mac-report-1.md`: Apple's `<_types.h>` defaults `_FORTIFY_SOURCE` to 2 and the driver defines 0). CI run 50629777328 (the push of
`e27bfed6`) is green on every job, macOS included [R: `gh run view 50629777328 --json jobs`], but it records no predefined-macro dump, so no macOS value here is measured.

### 1.2 What the comparison shows [R]

* **Only cerastes defines** (none of gcc/clang at any flag): `__EDG__ 1`, `__EDG_VERSION__ 700`, `__EDG_PTRDIFF_TYPE__`, `__EDG_SIZE_TYPE__`, `__SIGNED_CHARS__ 1`
  (C and C++; `$P/e.c23.txt` against the natives); in C++ also `__EDG_CONSTEXPR_ENABLED__`, `__EDG_IA64_ABI`, `__EDG_RUNTIME_USES_NAMESPACES`,
  `__EDG_TYPE_TRAITS_ENABLED`, `__RTTI`, `__ARRAY_OPERATORS`, `__PLACEMENT_DELETE`, `__VARIADIC_TEMPLATES`, `__CHAR16_T_AND_CHAR32_T`, `_ALIGNAS`, `_ALIGNAS_TYPE`, `_BOOL`,
  `_THROW_BAD_ALLOC`, `__cpp_coroutines`, `__cpp_explicit_bool`, `__cpp_modules`, `__has_keyword`, `__has_declspec_attribute`, `__has_constexpr_builtin` (`$P/../xdiff.txt`, the "edg_only" block, minus the
  limits and library names that differ only because libc++'s headers include other headers than libstdc++'s). Also `linux 1` and `unix 1`, defined in **strict** C23 and C++20
  (`__STRICT_ANSI__ 1` is defined too) where gcc and clang at `-std=c23`/`-std=c++20` define neither (they do at `-std=gnu23`).
* **cerastes never defines what the optimization level and hardening flags define** (Linux, header-derived macros included): `__OPTIMIZE__` (gcc and clang at `-O1` and up), `__OPTIMIZE_SIZE__` (`-Os`), `_FORTIFY_SOURCE`
  (**gcc-16 defines 3 at `-O1` and up** with no flag: `$P/c.gcc-16.-O2.txt`; clang does not), `__USE_FORTIFY_LEVEL` (glibc: 0 under cerastes, 3 under gcc `-O2`),
  `__USE_EXTERN_INLINES` (glibc, `-O1` and up), `__STRINGS_FORTIFIED`, `__SSP_STRONG__ 3` (gcc, Ubuntu default), `__CET__ 3` (gcc, Ubuntu default), `__PIC__`/`__pic__`/`__PIE__`/`__pie__ 2` (both, Ubuntu defaults).
  **cerastes defines `__NO_INLINE__ 1`**, which is what `-O0` does and `-O1` and up do not (and `__NO_MATH_INLINES 1`, clang-style). Flag-only: `__FAST_MATH__`, `__FINITE_MATH_ONLY__` (EDG 0), `__NO_MATH_ERRNO__`, `__ASSOCIATIVE_MATH__`, `__NO_SIGNED_ZEROS__`,
  `__NO_TRAPPING_MATH__`, `__RECIPROCAL_MATH__`, `__SANITIZE_ADDRESS__`, `__SANITIZE_THREAD__`, `__SSP__`, `__SSP_ALL__`, `__CHAR_UNSIGNED__`, `__EXCEPTIONS`, `__cpp_exceptions`, `__GXX_RTTI`, `__cpp_rtti`,
  `_OPENMP`, `_REENTRANT` (`-pthread`), `__STDC_HOSTED__` (`-ffreestanding`), the x86 ISA macros (`__SSE3__`, `__AVX2__`, `__FMA__`, `__BMI2__`, ... 50 names under `-march=native`; cerastes's file holds only the baseline).
* **Compiler identity differs between the natives themselves** and cerastes emulates one of them: `__clang__`, `__clang_major__`, `__clang_minor__`, `__clang_patchlevel__`, `__clang_version__`, `__llvm__` (clang only: gcc defines none);
  `__GNUC__` (EDG 4, clang 4, **gcc 16**), `__GNUC_MINOR__` (2, 2, 0), `__GNUG__` (4, 4, 16 in C++), `__VERSION__` (a string; **EDG's is the stale scrape**: `"Clang 21.1.6 (Fedora ...)"` while `__clang_version__` is `"21.1.8 "` and the installed clang says `"Ubuntu Clang 21.1.8 ..."`),
  `__GXX_ABI_VERSION` (1002, 1002, gcc 1021), `__GNUC_STDC_INLINE__` / `__GNUC_GNU_INLINE__` (C++: EDG and gcc the first, clang the second), `__GNUC_EXECUTION_CHARSET_NAME` (gcc only). macOS [I]: `__apple_build_version__`, `__APPLE_CC__` (scrape of Apple clang 15; the native Apple clang is newer).
* **Capability probes are macros in EDG** [R: the invocation records of `$P/r1.c` hold `__has_builtin`, `__has_feature`, `__has_attribute`]: `__has_builtin`, `__has_feature`, `__has_extension`, `__has_attribute`, `__has_cpp_attribute`, `__has_c_attribute`, `__has_warning`,
  `__is_identifier`. Their answers are the answering compiler's. (`__has_include`, `__has_include_next`, `__has_embed` are refused already: record 0075 item 10 (h), (l), question 642/647: the precedent for this rule.)
* **Library identity** (C++): cerastes reads **libc++** (`_LIBCPP_VERSION 210108`, `$P/e.c++20.txt`) on Linux and macOS; the native g++ and the Ubuntu clang++ read **libstdc++** (`__GLIBCXX__ 20260322`, `_GLIBCXX_RELEASE 16`: defined in both natives, undefined under cerastes).
* **Feature-test macros differ by value between cerastes and the natives, and between the natives**: `__cpp_constexpr` (EDG 201907, gcc/clang 202002), `__cpp_deduction_guides`, `__cpp_nontype_template_args`, `__cpp_static_assert`, `__cpp_structured_bindings`, `__cpp_unicode_characters`, `__cpp_lib_concepts`, and
  a dozen `__cpp_*` defined by one side only (`$P/../x.cls.txt`, blocks U and V); the `__cpp_lib_*` set differs with the library.
* **Agree everywhere** [R] (`$P/e.*`, `$P/c.*`, `$P/x.*`): `__STDC__`, `__STDC_VERSION__`, `__cplusplus`, `__STDC_HOSTED__` (no `-ffreestanding`), `__x86_64__`, `__LP64__`, `__linux__`, `__ELF__`, `__SIZEOF_*`, `__BYTE_ORDER__`, `__INT_MAX__` and the other limits, `__GLIBC__ 2`,
  `__GLIBC_MINOR__ 43`, `_GNU_SOURCE` (C++: all three define it; C: none), `__STRICT_ANSI__` (all define it at the harness's `-std=`). The many names whose spelling differs but whose value is the same (`INT_MIN`, `NULL`, `__CHAR16_TYPE__`, `__UINT32_FMTu__`, the `__DEC*`/`__FLT*N` families) were compared after normalization
  (`$P/../exp.py`) and are not listed.

### 1.3 The rule for membership (positive identification)

A name is in the set iff (i) its definition (presence or value) under cerastes's EDG configuration differs, in a way that can change what a program means, from its definition under **at least one** native build a user may run
(gcc or clang, any `-O`, the ordinary hardening/PIE/sanitizer/FP/ISA flags, on the platform the verifier runs on), **and** (ii) no user `-D` could make the two agree without the user naming the macro. Excluded by (i): standard macros (`__STDC_VERSION__`, `__cplusplus`, `__FILE__`, `__LINE__`, `__func__`: the mode is
the same: cerastes verifies `-std=c23` and `-std=c++20` only); platform facts that every build of the platform agrees on (`__linux__`, `__x86_64__`, `__LP64__`, `__SIZEOF_*`, `__BYTE_ORDER__`, `__GLIBC__`, limits); same value spelled differently. Excluded by (ii): user-controlled feature macros
(`_GNU_SOURCE`, `_DEFAULT_SOURCE`, `_POSIX_C_SOURCE`, `_XOPEN_SOURCE`, `NDEBUG`, `_LIBCPP_HARDENING_MODE`, glibc's `__USE_*` that follow them): neither build defines them unless the user passes the same `-D` to both, which is the user's configuration, stated in the pages
(`NDEBUG`: `verifying.adoc` "verify the program as if NDEBUG were off", unchanged); `__CERASTES__` (deliberately different: record 0008; `<cerastes.h>` and "Code under `#ifdef __CERASTES__` is what cerastes reads, by design"). Then **the list is closed and exact**: no prefix, no pattern, so that every member is evidenced and a newly meaningful name is added deliberately.

### 1.4 Groups

| group | members (exact) | in? | reason |
|---|---|---|---|
| **A. the front end's own** | `__EDG__`, `__EDG_VERSION__`, `__EDG_PTRDIFF_TYPE__`, `__EDG_SIZE_TYPE__`, `__EDG_CONSTEXPR_ENABLED__`, `__EDG_IA64_ABI`, `__EDG_RUNTIME_USES_NAMESPACES`, `__EDG_TYPE_TRAITS_ENABLED`, `__SIGNED_CHARS__`, `__RTTI`, `__ARRAY_OPERATORS`, `__PLACEMENT_DELETE`, `__VARIADIC_TEMPLATES`, `__CHAR16_T_AND_CHAR32_T`, `_ALIGNAS`, `_ALIGNAS_TYPE`, `_BOOL`, `_THROW_BAD_ALLOC`, `linux`, `unix` | in | cerastes defines them, no native build does (the clearest case: `#ifdef __EDG__` verifies a branch no native build compiles; `linux`/`unix` strict-mode quirk). (`__PRAGMA_REDEFINE_EXTNAME` is also defined by gcc: not in) |
| **B. optimization, hardening, code generation and fp model** | `_FORTIFY_SOURCE`, `_USE_FORTIFY_LEVEL` (Apple), `__USE_FORTIFY_LEVEL`, `__USE_EXTERN_INLINES`, `__STRINGS_FORTIFIED`, `__OPTIMIZE__`, `__OPTIMIZE_SIZE__`, `__NO_INLINE__`, `__NO_MATH_INLINES`, `__FAST_MATH__`, `__FINITE_MATH_ONLY__`, `__NO_MATH_ERRNO__`, `__ASSOCIATIVE_MATH__`, `__NO_SIGNED_ZEROS__`, `__NO_TRAPPING_MATH__`, `__RECIPROCAL_MATH__`, `__SANITIZE_ADDRESS__`, `__SANITIZE_THREAD__`, `__SSP__`, `__SSP_ALL__`, `__SSP_STRONG__`, `__PIC__`, `__pic__`, `__PIE__`, `__pie__`, `__CET__`, `__CHAR_UNSIGNED__`, `__EXCEPTIONS`, `__cpp_exceptions`, `__GXX_RTTI`, `__cpp_rtti`, `_OPENMP`, `_REENTRANT` | in | the build's flags and the distribution's defaults set them, cerastes cannot know them: this is question 667's own class (`_FORTIFY_SOURCE`, S2) and `__OPTIMIZE__` (the owner named it); `__USE_FORTIFY_LEVEL` and `__USE_EXTERN_INLINES` are glibc's derived values (a program reads them to learn the fortification the macros above set); `_USE_FORTIFY_LEVEL` is Apple's |
| **C. library identity** | `_LIBCPP_VERSION`, `_LIBCPP_ABI_VERSION`, `__GLIBCXX__`, `_GLIBCXX_RELEASE` | in | cerastes reads libc++, a native g++ (and an Ubuntu clang++) reads libstdc++ [R]. The other `_LIBCPP_*` (hardening modes, `_LIBCPP_PUSH_MACROS`, `_LIBCPP_VERBOSE_ABORT`) are **not** in: tests pin them (`macro_channel_*libcxx*`), the user sets them, a name that is undefined natively reads as 0 in both |
| **D. compiler identity and version** | `__clang__`, `__clang_major__`, `__clang_minor__`, `__clang_patchlevel__`, `__clang_version__`, `__llvm__`, `__GNUC__`, `__GNUC_MINOR__`, `__GNUC_PATCHLEVEL__`, `__GNUG__`, `__VERSION__`, `__GXX_ABI_VERSION`, `__GNUC_STDC_INLINE__`, `__GNUC_GNU_INLINE__`, `__apple_build_version__`, `__APPLE_CC__`, `__GNUC_EXECUTION_CHARSET_NAME`, `__GNUC_WIDE_EXECUTION_CHARSET_NAME` | in (owner may drop) | the same class and the commonest in real code (`#if defined(__GNUC__)`): cerastes emulates Clang 21 (`__GNUC__ 4`) while the build may be gcc 16, an older clang or Apple clang. **Largest user cost; no suite use.** |
| **E. capability probes** | `__has_builtin`, `__has_feature`, `__has_extension`, `__has_attribute`, `__has_cpp_attribute`, `__has_c_attribute`, `__has_warning`, `__is_identifier`, `__has_constexpr_builtin`, `__has_declspec_attribute`, `__has_keyword` | in (owner may drop) | the answer is EDG's, not the build compiler's; same reasoning as `__has_include` (0075 item 10 (l)). `<cerastes.h>` reads `__has_cpp_attribute`/`__has_c_attribute` in `#if` lines of a protected file [R: `include/cerastes.h:34-39`]: exempt (protected position) |
| F. feature-test macros | `__cpp_*` (the ~15 that differ by value or presence, section 1.2) and `__cpp_lib_*`, `__STDCPP_*` | **later** (owner) | the standard's portability mechanism: reads are idiomatic, the values differ legitimately between compilers; refusing all would block most modern C++; the value-differing subset needs a regenerated list per toolchain |
| G. instruction set | `__MMX__`, `__SSE*__`, `__AVX*__`, `__FMA__`, `__BMI*__`, `__POPCNT__`, `__LZCNT__`, `__F16C__`, `__AES__`, ... (50 names), `__ARM_NEON`, `__ARM_FEATURE_*` | **later** (owner) | `-march` changes them; the baseline is equal by platform; refuse by enumeration when the owner wants it |

Excluded on purpose, each with the reason of 1.3: `NDEBUG`, `_GNU_SOURCE`, `_DEFAULT_SOURCE`, `_POSIX_C_SOURCE`, `__USE_GNU`, `__STDC_VERSION__`, `__cplusplus`, `__STDC_HOSTED__`, `__x86_64__`, `__aarch64__`, `__linux__`, `__APPLE__`, `__MACH__`, `__GLIBC__`, `__LP64__`, `_LP64`, `__SIZEOF_*`, `__BYTE_ORDER__`, `__CHAR_BIT__`, the limits, `__FILE__`, `__LINE__`, `__DATE__`/`__TIME__`/`__TIMESTAMP__` (already refused as literals: question 647/M8, `lit_reject_macro_*`), `__COUNTER__`/`__INCLUDE_LEVEL__`/`_Pragma` (refused: record 0074 item 18), `__CERASTES__`, `__STRICT_ANSI__` (all agree at the harness's modes; a native `-std=gnu*` build differs: [I] documented, as `NDEBUG`).

### 1.5 The recommended first build

Groups A to E: 88 exact names (A 20, B 33, C 4, D 18, E 11; counted from the table above). The data file is one table in `src/backend/config_macros.cpp`, `{name, group}`; the group picks the sentence of the diagnostic. [I] A name present on one platform only (`__apple_build_version__`) is harmless on the other: a program that mentions it is refused on both, the same everywhere (the list is the same on every platform, so that a program refused on one is refused on all).

### 1.6 Commands (the evidence)

```
P=$S/667/probes   # gcc-16/clang-21 -dM -E over hc.c/hx.cpp at -O0..-Og -> c.*.txt, x.*.txt; cerastes-fe --list_macros -> e.c23.txt, e.c++20.txt
EDG_BASE=$W/third_party/edg/bases/docker/dev-env/clang $S/frozen/base/cerastes-fe <print_edg_command args minus -D__CERASTES__ and -I/--sys_include> --c23 --list_macros hc.c
python3 $S/667/cmp.py c|x ; show2.py ; exp.py ; cls.py   # tables: cdiff.txt xdiff.txt c.cls.txt x.cls.txt cexp.txt xexp.txt
fm/ : the 68-flag matrix (flag-dependent names), pre/ : the same over an empty file (predefined only: 474 C names differ, almost all spelling, `__FLT*`, `__INT*_FMT*`)
```
`cerastes-fe` needs `EDG_BASE` in the environment (the driver sets it itself: `verify_main.cpp:353`); without it, "cannot open predefined macro file" [R].

## 2. Where and how

### 2.1 What EDG reports [R: `$P/r1.c`, `$P/r2.c` through `cerastes-fe --il_display`]

| source text | invocation record | position |
|---|---|---|
| `#if __EDG__ > 0`, `#elif __EDG_VERSION__ > 1` | one record each, root, `parent_macro_index 0` | `start` = the name's place in the directive line |
| `#ifdef __EDG__`, `#ifndef __EDG__`, `#if defined(__EDG__)`, `#if defined __EDG__`, `#elifdef __EDG__` | **none** | the preprocessor tests the macro table, no expansion |
| `#if __OPTIMIZE__`, `#ifdef __OPTIMIZE__` where the name is undefined | **none** | nothing is invoked |
| `int m = __EDG__;` | one record, root | the name's place |
| `#define MY __EDG__` ... `int n = MY;` | record `MY` (root, own), child `__EDG__` (`parent` = MY's, `start` = the replacement list in the `#define`) | child's `start` is in own text |
| `#if __has_builtin(x)`, `__has_feature`, `__has_attribute` | one record each (they are macros in EDG) | in the directive |
| `#if __GNUC_PREREQ(4, 0)` (glibc `<features.h>`, own text) | `__GNUC_PREREQ` root in own text, children `__GNUC__`, `__GNUC_MINOR__` with `start` in glibc's definition line (seq 240) | the **root** is in own text |
| `#if CAT(__EDG, __) > 0` with `#define CAT(a,b) a##b` | `CAT` root (own), child `__EDG__` (own `start`) | |
| `#if CAT(__OPTIM, IZE__) > 0` (`__OPTIMIZE__` undefined) | `CAT` only | no child: **invisible to the records** |
| `-DX=__EDG_VERSION__`, `#if X` | `X` root (own), child `__EDG_VERSION__` with `start.seq 0` | the root is own |
| a system header's own `#if __GNUC__`, `__USE_FORTIFY_LEVEL` | records rooted in the system file | protected: exempt (as today for `__has_include`) |

So: **records alone cannot find a read** (`#ifdef`, `defined`, undefined names), **text alone cannot find an expansion through a macro of a system header**. Both, as the `__COUNTER__`
channel does (decision 0074 item 18: the text scan plus the front end's records), and as `__has_include` does (0075 item 10 (h) text, (l) records).

### 2.2 D1: the text scan (own files)

* **Reader**: `pp_identifiers` (`src/backend/pp_scan.cpp`), already run over every own file by `check_preprocessor_operators` (`annotation_checks.cpp:2372`, the files `collect_own_files` returns, `own_source_file`:
  not a system file by path, library files and vlibc sources included). It reports every identifier outside comments, string literals and header names, a skipped `#if 0` group and `#error` lines included, and (over-approximating) the identifier runs inside character literals, raw strings and pp-numbers.
* **Change to the reader**: add `PpHazards::macro_operands` (positions of the identifier that is the macro name of a `#define` (`define_stage == 1`, `pp_scan.cpp:772`) or `#undef`). A token on such a position is not a read.
  `#undef` is a directive name today (`directive_name`, line 151) and has no stage: add one stage flag for "the next identifier is the operand".
* **Rule**: any other token whose spelling is in the list → a `ConfigRead{file, line, col, name}`; **not reported here**: appended to a file-static list in `annotation_checks.cpp` (or `run_state`), reported at the last gate (2.4).
  This keeps every existing diagnostic and expectation as it is.
* **Names formed by `##`**: the pool/fixpoint of that function (`PpPool`, `pp_spell(name, pool, 2U, true, how)`) already decides "the preprocessor can form this identifier from the pieces of the program and of the macros it reaches" for the triggers `__COUNTER__` and `_Pragma`. Add the list's names to a second trigger set, same call, same reporting position
  (the first own place that supplies a piece), deferred like the others. This is the only way to see `CAT(__OPTIM, IZE__)` (2.1). The list being exact names (no prefix) is what makes this decidable.
* **A macro of the command line** whose replacement list holds a listed name (`-DX=__EDG__`): `pp_macro_definitions` already returns the IL's macro list with `own == false` for such macros; a body token in the list → refused at no position, "defined on the command line"
  (the driver's own `-D__CERASTES__=1` and macOS's `-D_FORTIFY_SOURCE=0` have bodies `1` and `0`: nothing; the **operand** `_FORTIFY_SOURCE` of the driver's define is the macro's name, not a read: S3 below).

### 2.3 D2: the invocation records

`report_config_macro_reads()` in `macro_channel.cpp`, beside `report_program_macros_in_protected_files`, with the same `Tree` helper (internal error on an inconsistent tree, exit 3):
for every record `r` with `r->assoc_macro` named in the list: take `root_of(tree, r)`; if the root's `start.seq != 0` and `seq_in_verified_file(root.start.seq) && !seq_is_protected(root.start.seq)` (own text), report at the **root's** position (the line that wrote the use), once per (root line, name).
A root with no position, or in a protected file (a system header's own read, `<cerastes.h>`'s `__has_cpp_attribute`, vlibc's own sources as `is_vlibc_own_use`), is exempt. This is the mirror of item 4's channel: item 4 refuses a program macro **invoked from** a protected file; this refuses a protected macro **invoked from** the program.

### 2.4 The diagnostic and where it runs

* `src/backend/diagnostics.def`, after `program_macro_in_system_file`:
  ```
  CERASTES_DIAG(config_macro_read, error,
                "the macro \"%s\" is read here, and %s: cerastes would verify another program than the one that is built (decision 0011 item 4, question 667). Test a macro of your own instead, and give the same -D to cerastes and to your build")
  ```
  `%s` second argument by group: A `cerastes defines it and no ordinary compiler does` ; B `an ordinary build defines it from its optimization, hardening, sanitizer or floating-point flags, which cerastes does not model` ; C `cerastes reads libc++, and a build may read libstdc++` ;
  D `cerastes reads as Clang 21, and your build may be gcc, another Clang or Apple clang` ; E `the answer is the front end's, not your compiler's`. The `expect:` form is `rejected cerastes-config_macro_read @ L<n>`.
* **Run order** (`src/backend/encode.cpp:45112`): after `enc.run`, `if (reported_count() != 0U) return;` then item 4's `report_program_macros_in_protected_files()`, then **new**: `if (report_config_macro_reads()) return;` (the deferred D1 list, then D2). A program refused for any other reason keeps that one error (the pins `lit_reject_macro_version_arg.c`, `char_reject_macro_version.c`, `pp_has_attr_pragma.cpp` are such). Verify mode only; `cerastes-fe` (walk mode) never reports it, as `program_macro_in_system_file`.
* **Order within the gate**: item 4 first (a program that breaks the protected files is refused for that), then ours.

### 2.5 The driver's `-D` and S3

* The driver defines `__CERASTES__=1` always and `_FORTIFY_SOURCE=0` on macOS (`build_edg_command`, `verify_main.cpp:481-495`). These are command-line macros whose **names** are the operands of the definition, not reads: D1 does not see them (they are not in an own file), D2 sees records only when something expands them: Apple's `<_types.h>` (`#ifndef _FORTIFY_SOURCE`, a protected root: exempt) and `<_string.h>`'s `#if _FORTIFY_SOURCE > 0` (protected root: exempt). A program's own `#if _FORTIFY_SOURCE > 0` is an own root: refused. So S2 closes.
* S3 (record 0075 item 14: the macro channel would refuse the driver's define if a system header expanded it outside an `#if`/`#elif`, `program_macro_in_system_file`): unchanged; this rule adds no case to it. [I] the two never conflict: S3 fires on a protected root, this on an own root.
* `check_vlibc_headers.sh` drops `-D_FORTIFY_SOURCE=` for `cerastes-fe`: unchanged (walk mode never reports `config_macro_read`).

## 3. What changes

### 3.1 The suite [R: `$S/667/scan_suite.py` over `tests/`, `doc/modules/ROOT/examples/`, `third_party/vlibc/src` and `include`; comments and string literals removed; groups A to E and the user-set names]

Reads of a listed name in own text: **none** in group A, B (as a read), C, D (as a read), E.
Mentions that are not reads, or are refused already:
* `tests/vlibc/negative/string_reject_fortified.c:7,8`: `#define _FORTIFY_SOURCE 2`, `#define __OPTIMIZE__ 1`: `#define` operands, **exempt**; the test keeps its verdict (`annotation_reserved_library`).
* `tests/annotations/macro_channel_feature_libcxx.cpp`, `macro_channel_libcxx_nested_ok.cpp` and the `negative/` partners: `_LIBCPP_HARDENING_MODE*` (not in the list), `_LIBCPP_OVERRIDABLE_FUNC_VIS`, `_LIBCPP_PUSH_MACROS`, `_LIBCPP_VERBOSE_ABORT` (not in the list). **Why the library group is four names and not `_LIBCPP_*`**: a prefix would flip four must-verify and negative tests.
* `tests/memory/negative/lit_reject_macro_version_arg.c:23`, `char_reject_macro_version.c:10`: `__VERSION__` (group D) in code: **refused already** by the literal rule; with the last gate they keep their one error.
* `tests/annotations/negative/pp_has_attr_pragma.cpp:17,20`: `__has_cpp_attribute(nodiscard)` (group E): refused already (`preprocessor_state_change`); last gate keeps it. Also the `macro_define_has_*`, `macro_undef_has_*`, `macro_in_active_group.cpp`, `macro_not_in_a_string.cpp` tests, which **define or undefine** `__has_cpp_attribute`/`__has_c_attribute` (operands: exempt) and `macro_predefined_undef_clang_after.cpp` (`#undef __clang__`: operand, exempt): all refused already by `annotation_macro_changed` or the predefined-macro rule.
* `tests/scalar/assert_ndebug.c` (`#define NDEBUG`), `macro_channel_feature_gnu_source.c`/`posix.c` (`#ifndef _GNU_SOURCE`, `_POSIX_C_SOURCE`), `third_party/vlibc/src/alloc_glue_posix.c` (`#define _DEFAULT_SOURCE 1`): user-set names, not in the list.
* `include/cerastes.h:34-39`: `__has_cpp_attribute`, `__has_c_attribute` in `#if` lines: protected file, exempt in D1 (not an own file) and in D2 (protected root).
* `doc/modules/ROOT/pages/verifying.adoc:341-349`: prose (`+#if _FORTIFY_SOURCE > 0+`): to be rewritten (section 4).
**No test file is refused that verifies or fails for another reason today; no `expect:` line changes (invariant 1).** [R] `scan_suite.py` output above; [I] the `scripts/` tests that write C text into a temp file (`test_run_tests.py`) were not scanned.
vlibc: no listed name in `third_party/vlibc/include/vlibc/*.h` or `src/*.c` outside comments [R]; a future vlibc source that reads one would be refused (its sources are own text in verify mode) and the CI's `check_vlibc_headers.sh` would show it.

### 3.2 New tests (invariant 2: each rule a must-verify and a must-fail), `tests/scalar/` (C, `mode: c23`) and `negative/`, a few C++
Must-fail (`// expect: rejected cerastes-config_macro_read @ L<n>`; each one name, one line, one cause; `platform: linux` where glibc is needed):
1. `config_read_fortify_if.c`: `#if _FORTIFY_SOURCE > 0` (A: S2's own case; undefined on Linux, so no record: D1).
2. `config_read_optimize_ifdef.c`: `#ifdef __OPTIMIZE__`.
3. `config_read_edg_defined.c`: `#if defined(__EDG__)` (no record, defined name).
4. `config_read_edg_code.c`: `int n = __EDG_VERSION__;` (a read in code).
5. `config_read_macro_body_unused.c`: `#define M __EDG__` never used (D1, text; the strict reading).
6. `config_read_paste_undefined.c`: `#define CAT(a, b) a##b` and `#if CAT(__OPTIM, IZE__)` (the pool; D2 cannot see it).
7. `config_read_paste_defined.c`: `CAT(__EDG, __)` (D2 and the pool).
8. `config_read_through_system_macro.c` (linux): `#include <stdlib.h>`, `#if __GNUC_PREREQ(4, 0)` (D2: the root is own text, the child `__GNUC__` is in glibc's line).
9. `config_read_command_line.c` with `// options: -DX=__EDG_VERSION__` (README's closed list admits `-D<name>=<value>`) and `#if X` (D2's root; plus the command-line macro of D1).
10. `config_read_gnuc_ifdef.c` (D), `config_read_has_builtin.c` (E), `config_read_libcpp_version.cpp` (C++20, C).
11. `config_read_elif.c`: `#elif __clang__` after `#if 0` (an `#elif`).
Must-verify neighbours (`native-ok`, a `twin:` to the matching must-fail):
a. `config_own_macro_ifdef.c`: `#ifdef MY_CONFIG` with `-D MY_CONFIG`... (the way out the message names) and an unset one, both verified.
b. `config_names_in_comments_and_strings.c`: the listed names in comments and string literals only, plus `#include <string.h>`, `<stdlib.h>` (system headers read `__OPTIMIZE__`, `_FORTIFY_SOURCE`, `__GNUC__`, `__USE_FORTIFY_LEVEL` freely: the system read is kept).
c. `config_define_operand.c`: `#undef __OPTIMIZE__` / `#define __OPTIMIZE__ 1` and `#undef _FORTIFY_SOURCE` / `#define _FORTIFY_SOURCE 0` as operands, with no read (the exemption), before no system include that would fortify (a platform-neutral shape: define after all includes; glibc's `__OPTIMIZE__` then unused).
d. `config_has_include_unchanged`: not needed (existing).
The existing `string_reject_fortified.c` stays the must-fail twin of its own rule (it is also the evidence that a define-only mention does not trip this one).
A self-test (`cerastes --selftest`, `src/driver/selftest.cpp`) for the new `PpHazards::macro_operands` and the list (every member spelled as an identifier; no duplicate; a name in the list is not user-set), as `line_is_if_or_elif_directive` is tested there.

### 3.3 A drift check (optional, a script, not in the first build)
`scripts/check_config_macros.py`: for the two native compilers of the profile and EDG, over an empty file and a header set, at `-O0/-O2` and a few flags, list the names whose normalized value differs, minus a committed `agreed` list of families (limits, `__FLT*`, `__INT*_FMT*`, ...), and fail on a name that is in neither the refused list nor the agreed list. [I] about 470 differing names today, almost all spelling (`pre/diff.C.txt`); the agreed-family regexes would be the larger part of the work (half a day). Without it the list is a reviewed table; with it a new compiler release that adds a hardening macro is noticed in the nightly.

## 4. The record text and the page sentence

### 4.1 Decision 0011 item 4: a new sub-item, after "No program macro inside a trusted file"
(Style of that sub-item; the amendment line at the end of the record: `*2026-12-2x, amended in M4.6 session 9 (question 667): item 4 - no configuration macro read in a verified file (config_macro_read).*`; decision 0075 item 14's residual S2 and the "As built" line cite it.)

> - **No configuration macro read in a verified file** (M4.6 session 9, question 667; the design `internal/pending/m4.6/s9/667/design-667.md`).
>   What cerastes verifies must be the program that is built. A macro that cerastes's front end defines, or leaves undefined, differently from an ordinary build of the same platform, in a way that
>   can change what a program means, is a **configuration macro**: the front end's own (`__EDG__`, `__EDG_VERSION__`, ...; `linux` and `unix`, which it defines in strict mode), what the build's optimization,
>   hardening, sanitizer, exception and floating-point flags and its distribution's defaults set (`__OPTIMIZE__`, `__NO_INLINE__`, `_FORTIFY_SOURCE`, `__USE_FORTIFY_LEVEL`, `__SSP_STRONG__`, `__PIC__`, `__FAST_MATH__`, ...),
>   the library's identity (`_LIBCPP_VERSION`, `__GLIBCXX__`), the compiler's identity and version (`__clang__`, `__GNUC__`, `__VERSION__`, ...) and its capability probes (`__has_builtin`, `__has_feature`, `__has_attribute`, ...).
>   The names are a **closed list of exact names** (`src/backend/config_macros.cpp`, each with its group and its evidence in the design); a pattern or prefix is never used. A verified file (the main file and every file that is not a
>   system file: a library file and vlibc's sources included) whose own text holds such a name as an identifier, anywhere (an `#if`, `#elif`, `#ifdef`, `#ifndef`, `defined`, code, a macro's replacement list, a skipped group), is refused
>   (`config_macro_read`, at the token), except where the identifier is the macro name of a `#define` or `#undef` (writing the macro is not reading it). Two more routes are refused, by positive identification: a name the preprocessor can
>   **form** by pasting identifiers of the program and of the macros it reaches (the pool of decision 0074 item 18, with these names as a second set of triggers), and an **expansion** that the program's own text starts and that reaches a
>   listed macro through a macro of a system header (`__GNUC_PREREQ(4, 0)`), a macro of the program, or a macro of the command line (`-DX=__EDG__`, `#if X`), decided from the front end's macro invocation records (`MACRO_INVOCATION_TREE_IN_IL`):
>   a record of a listed macro whose outermost invocation lies in the program's own text. A macro of the command line whose replacement list holds a listed name is refused at no position. **Not covered, and why:** a system header's own read of a listed
>   macro (the system files are trusted for what they say, item 5; every one of these names is read in `<features.h>`, `<sys/cdefs.h>`, libc++ and `<cerastes.h>`, whose records are rooted in a protected file); user-controlled feature macros (`_GNU_SOURCE`,
>   `_POSIX_C_SOURCE`, `NDEBUG`, `_LIBCPP_HARDENING_MODE`: the user gives the same `-D` to both builds); the standard's and the platform's macros, which every build agrees on; `__CERASTES__`, which differs on purpose (decision 0008). **Reported
>   last**, as item 4's first sub-item: after the encoder and only when nothing else was reported, so that a program refused for another reason keeps that error alone. Verify mode only (`cerastes-fe` never reports it).
>   Open, fail closed: a name the list does not hold (a new compiler release's flag macro; the feature-test macros `__cpp_*`, `__cpp_lib_*` and the instruction-set macros, which the owner left to M8), the text of a file that changes on disk between the front end's read and the scan, and a macro
>   reached only through `#include MACRO` (computed includes are read as text). Residual S2 of decision 0075 item 14 is closed by this item (`#if _FORTIFY_SOURCE > 0` is refused on both platforms); S3 is unchanged.

### 4.2 Decision 0075 item 14: replace the S2 residual
"(S2) ... older than this row and not refused today (the owner is asked ...)" becomes: "(S2) closed in session 9: decision 0011 item 4's rule 'No configuration macro read in a verified file' refuses a program's own text that reads `_FORTIFY_SOURCE` (and `__OPTIMIZE__`, `__EDG__`, and the rest of its list); the sentence in the item's status paragraph (the wrong verification this amendment made reachable) is struck."

### 4.3 The page (`verifying.adoc`)
Replace the sentences at lines 346-348 ("It also means that your own code that tests `+_FORTIFY_SOURCE+` ... do not make what a function computes depend on it.") by: "Your own code may not test `+_FORTIFY_SOURCE+` (nor `+__OPTIMIZE__+`: see <<config-macros>>): cerastes would read another value than your build, so it is rejected." And a new section after the "macro-in-system-file" paragraph:

> [[config-macros]]
> A macro that cerastes defines differently from your build is a configuration macro, and a program may not read it. cerastes's front end defines `+__EDG__+` and `+__EDG_VERSION__+`, defines `+__GNUC__+` as 4, answers `+__has_builtin+` for itself, reads libc++, and defines none of what your build's flags define: `+__OPTIMIZE__+` (and `+__NO_INLINE__+` is always defined), `+_FORTIFY_SOURCE+` (GCC defines 3 at `-O2`, Apple's headers default to 2, cerastes defines 0 there), `+__SSP_STRONG__+`, `+__PIC__+`, `+__FAST_MATH__+`, the instruction-set macros. A program whose own text names one of them, in `+#if+`, `+#ifdef+`, `+defined+`, in code or in a macro it defines, is rejected with `+cerastes-config_macro_read+` at that place: the branch cerastes verifies would not be the one your compiler builds. Writing the macro (`+#define+`, `+#undef+`) is not reading it, and the system headers read all of them freely. To choose by configuration, test a macro of your own and give the same `+-D+` to cerastes and to your build (cerastes accepts `+-D+` of any name that is not reserved). The list is closed and is in the reference (xref: error-messages). The standard's macros (`+__cplusplus+`, `+__STDC_VERSION__+`), the platform's (`+__linux__+`, `+__x86_64__+`, `+__SIZEOF_INT__+`), `+NDEBUG+` and the feature-test macros that you pass yourself (`+_GNU_SOURCE+`, `+_POSIX_C_SOURCE+`) are not on it.

Plus `error-messages.adoc` (the tag with its group sentences and one example pair), `tests/README.md` (the `scalar/` row), and each doc example is a test with `expect:` lines (invariant 8): one rejected and one fixed example (own macro), as `macro_in_system_file_rejected.c`/`_fixed.c`.

## 5. Risks (the briefing's list)

1. **A macro read inside a macro body defined in the program but expanded only in a system header.** D1 sees the token in the `#define` line wherever the macro is expanded: caught (test 5). The reverse, **a system macro whose replacement list holds a listed name, invoked by own text** (`__GNUC_PREREQ`): D2 (test 8) [R]. A system macro invoked by *another* system macro: protected root, exempt, correct.
2. **`__has_include`, `__has_builtin`, `__has_attribute`.** `__has_include*` and `__has_embed` stay as they are (their own refusal and tag `unsupported_expression`); D1/D2 do not list them (no double report; the written-lines set of `report_file_queries_of_the_program` is untouched). `__has_builtin`, `__has_feature`, `__has_extension`, `__has_attribute`, `__has_cpp_attribute`, `__has_c_attribute`, `__has_warning`, `__is_identifier`: group E; EDG records them as macros [R], so D2 sees `#if __has_builtin(x)` and D1 sees `defined(__has_builtin)`. `<cerastes.h>`'s own `#if __has_cpp_attribute(cerastes::requires)` is a protected root [R `include/cerastes.h:34-39`]. **The two tests that `#define __has_cpp_attribute(x) 0` keep their `annotation_macro_changed`.**
3. **C++ feature-test macros.** Group F, later: reads are idiomatic and their values legitimately differ between compilers (`__cpp_constexpr` EDG 201907, clang and gcc 202002) and with the library (`__cpp_lib_*`). Refusing the differing subset is possible (a list per toolchain; the drift check of 3.3 produces it); the owner decides. Until then a residual, stated on the page and in 0075's residual list, as `__has_embed` was before question 642.
4. **`NDEBUG`.** Out (user-controlled; the same `-D` goes to both builds; `verifying.adoc:1224-1227` already says to verify as if it were off). [I] the same argument covers `_GNU_SOURCE`, `_POSIX_C_SOURCE`.
5. **`-std` differences.** `linux`/`unix` are in group A only because EDG defines them in strict mode; `__STRICT_ANSI__` is defined by all three at the harness's modes. A native `-std=gnu23` build differs ([I]); not listed (no evidence of a use; the user flag is a language-mode choice that the verifier does not support: `--c23`/`--c++20` only).
6. **Macro read in a skipped group.** Refused (the strict reading): `#if 0 ... __EDG__ ... #endif` and include guards named like a member; the existing `__COUNTER__` rule does the same ([R] `annotation_checks.cpp:1927`).
7. **A `#include` computed from a macro** (`#include MACRO`): D1 sees the tokens in the own file; the name inside a system header is not own text. Fine.
8. **vlibc's headers and sources are own text in verify mode** (library class, record 0046 item 3; 0075 item 15): they must not read a listed name. [R] none does today.
9. **False positives**: `linux`, `unix` are the only non-reserved identifiers in the list; used as a variable, a member or a function name they already fail (the macro expands to `1`, and EDG says so). A program that mentions `linux` in an `#ifdef` is refused: intended.
10. **The macOS value of `_FORTIFY_SOURCE`** is the one place the verifier and the build disagree **on the same name by construction** (cerastes sets 0, the SDK 2): no program may read it; a program that sets it itself (`#define _FORTIFY_SOURCE 2` before `<string.h>`) is as today (fail closed at the call, item 14).
11. **A user `#define` of a listed name then a read** (`#define __OPTIMIZE__ 1` then `#if __OPTIMIZE__`): refused at the read (the strict reading: not decided by the definition's presence). [I] a program's definition would be what both builds see; refusing it is conservative and costs no suite test.
12. **Cost of the scan**: the files are read by `pp_identifiers` already; the added work is a hash lookup per identifier and a pass over the records (the record scan of item 4 reads them all: thousands per header). [I] negligible.

## 6. Work and audit (for the plan that builds it)

* New: `src/backend/config_macros.h/.cpp` (list + group sentences + `is_config_macro`), `diagnostics.def` tag, `pp_scan.{h,cpp}` operand positions, `annotation_checks.cpp` (D1 collection, second trigger set), `macro_channel.cpp` (D2 + the report function), `encode.cpp` (one call), `src/driver/selftest.cpp` cases, `scripts/check_config_macros.py` (optional). ~400 lines of C++, ~25 tests, 2 doc pages, 1 record sub-item, 1 amendment of 0075 item 14.
* One session for the build, one audit round with escapes in the shapes of Audit G (`config_read_*`: pastes with `##` through three levels, `__VA_OPT__`, a raw string holding a name, a `#define` operand followed by a read on the same line, `#undef X` then `X`, a name inside `#pragma`, inside `#line`, a UCN spelling `\u005f_EDG__`).
* The macOS side cannot be run here: [I] the list is the same on both platforms; the CI's macOS job runs the new tests (the `platform: linux` ones excepted).

## 7. Questions for the owner (to be answered before the build; each has a default)

1. **Groups D (compiler identity: `__GNUC__`, `__clang__`, `__VERSION__`, ...) and E (`__has_builtin`, `__has_attribute`, ...)** in the first build? They are the commonest tests in portable C and the clearest "defined differently" (`__GNUC__` is 4 under cerastes and 16 under gcc-16). No suite test reads them. *Recommendation: in* (the same reasoning as `__has_include`, question 647; the diagnostic names the way out). *Default if unanswered:* in. Alternative: A to C now, D and E in M8 with a pinned test and a page sentence (their absence stays a stated residual).
2. **Groups F (`__cpp_*`, `__cpp_lib_*`) and G (instruction-set macros)** now or later? *Recommendation: later* (M8), as stated residuals: F is the standard's portability mechanism and legitimately differs; G changes only with `-march`. Adding them later is adding names to the list (no new mechanism). *Default:* later.
3. **The strict reading of a skipped group and an unused `#define M __EDG__`** (refused, as `__COUNTER__` is). *Recommendation: as designed.*
