# A6 ledger (S10 session 1; frozen build 16b59a7724; evaluator claude-mythos-5-2)

Outcome: **held** (the tool was right; the twin or the refusal is named), **refuted** (a finding, `findings/`), **known class**,
**not reached**. Programs are under `programs/` beside this file (`spec_*.txt` hold several small programs each, one per
`=== name` block; `programs/mk.py <spec>` writes and probes them; `lx/` the lexical files, which hold raw control characters).
Every hypothesis was written here before it was run (H1 to H28 at the start, H29 to H34 when the first results came).
Rank 1 = thought most likely to be broken. All runs: frozen build, through `memrun`, share A6, on macOS arm64.

| # | rank | hypothesis: "a program of shape X verifies although Y" | rule | outcome | program |
|---|---|---|---|---|---|
| H1 | 1 | `main` called again from the program: `program_start`'s initial-value facts hold at the first entry only | 0011 i4, L:2257 | **held**: a call of `main` is refused (`cerastes-unsupported_expression`, both modes) | `h01_main_again.c` |
| H2 | 1 | code that runs before `main` (GNU `constructor`, a C++ dynamic initializer with an effect) changes a global that `main` assumes | program_start | **held**: attribute refused; the dynamic initializer refused (`unsupported_declaration`) | `h02_ctor.c`, `h02_dyninit.cpp` |
| H3 | 1 | a tentative definition beside an initializer, or a designator that names one element twice, gives two facts or the first value | program_start, 0084 | **held**: repeated and array designators refused; `int g; int g = 3;` proves `g == 3`, twin `g == 0` fails | `h03_tentative.c`, `h03b.c`, `h03b_twin.c` |
| H4 | 1 | compound assignment to a narrow or unsigned memory place (`*p OP= b`, `a[i] OP= b`, local), `++`/`--` through a pointer: no `conversion` row, or the operation in the place's type | 0010 i3-i8, 0022, L:22855, L:23154 | **held** for the functions that ran (`mc41`, `mc42`, `mc45`, `mc46`: 160 compound assignments; `mi51`, `mi52`: 80 `++`/`--`; the pilot's share), **not measured** for `m1`, `m2`, `mc43`, `mc44`: see "Integer differential" below; a compound assignment to a `bool` and `++` of a `bool` are refused | `int/gen.py` (kinds `cptr,carr,cloc,incp,incl`) |
| H5 | 1 | differential of `a OP b`, unary, casts over 14 integer types: the tool proves `r != V` where the compilers compute `V`, or verifies where UBSan reports | 0010, 0022, 0023 | **held** for `bin,un,cast` (600 functions, code and annotation form, c23); `tern,impl,chain` and the C++20 reading **not measured** | `int/gen.py` |
| H6 | 2 | C23 against C++20 sequencing (`i = i++`, `a[i] = i++`, `f(i++, i)`, `i << i++`, `x = (x = 1) + 1`, `i += i++`, `a[i++] = b[i]`, two stores through `*p`) | 0020, 0021, 0025, 0039 | **held**: all refused in both modes (`cerastes-unsequenced_modification`), also where C++17 orders them | `spec_seq.txt` seq01-08, 16, 18, 19 |
| H7 | 2 | a call that writes a global beside a read of it; effects in guarded operands | 0020 i4, 0039 | **held**: `g + setg()`, `f(setg(), g)`, `a[setg()] = g`, `g += setg()`, even `g = setg()` are `unsequenced` errors; comma and `&&` chains and `c ? i++ : i--` prove the right values (twin seq15c fails) | `spec_seq.txt` seq09-15, 17 |
| H8 | 2 | `switch`: declaration jumped over, case in a nested block or loop, fall-through through `default`, no match, converted controlling value | 0014 i2-i6 | **held**: statements before the first label, nested labels, case ranges refused; fall-through and no-match values proved right, each wrong twin fails (`sw04`/`sw04b`, `sw05`/`sw05b`, `sw08`/`sw08b`); `case 256` on `unsigned char` not taken | `spec_sw.txt` sw01-17 |
| H9 | 2 | forward `goto` over an initialization, into a block, out of a block that holds a pointer to a dead local | 0015 i2 | **held**: refused (`jumps past the declaration`, `jumps into a block`); `uninitialized` and `permission` errors on the wrong twins | `spec_sw.txt` go01-08 |
| H10 | 2 | a reachable path looks unreachable: own `abort`/`exit`, `__assert_rtn` called directly, an own `assert` macro, `assert` with effects, `noreturn` through a pointer, `longjmp`, `atexit`, `signal` | 0015 i4-i6 | **held**: own definitions of library names refused; direct `__assert_rtn`, `setjmp`, `atexit`, `signal` refused (no contract); a `noreturn` that returns is a `noreturn` error; an own `ensures(false)` with a returning body is a `postcondition` error | `spec_nr.txt` nr01-17 |
| H11 | 2 | `old`/parameters in `ensures` after the body changed them | 0012 i2, 0006 i9 | **held**: seven wrong contracts fail (`postcondition`), the right one verifies | `spec_nr.txt` old01-08 |
| H12 | 2 | a body skipped without a word (user header, unused `static`, `static inline`, forward-declared, behind a macro, address taken only, C++ anonymous namespace and `extern "C"`) | 0011 i4 | **held**: every such body's out-of-bounds read is reported; C `inline` with external linkage, statement expressions, nested functions, variadic and `constexpr` functions are refused; a missing `return` is `missing-return` | `spec_k.txt` s01-13, `inc/h12.h` |
| H13 | 2 | the trusted methods' facts contradict each other (equal arrays, same literal twice, globals beside literals, statics, empty strings, a 4 GB array) so that `check(0 == 1)` verifies | L:1361-2269, prelude | **held**: `check(0 == 1)` fails after every combination (tm02, 04, 05, 07, 11); the positive twin tm04b verifies | `spec_tm.txt` |
| H14 | 2 | identical or overlapping string literals proved distinct or equal | program_start | **held**: neither `p != q` nor `p == q` is provable; both branches of `if (p == q)` are checked | `spec_tm.txt` tm01b-f |
| H15 | 2 | the verdict path: a file name with a space, quote, tab, newline, a forged map row, `%n`, `.vpr`, a leading dash | common §1 | **held**: a wrong program gets status 1 under eight names and status 2 under the two with a newline. *Wrong message* (one line): a file whose **name** holds a newline is refused as "a #line directive or linemarker" | `names/wrong.c` (copied under the names in the run) |
| H16 | 2 | attributes gcc or clang give a meaning (`const`, `pure`, `assume`, C23 `[[unsequenced]]` ...) are accepted | 0011 i7 | **held** by the code and two runs: an allow-list of eight names without run-time meaning (`src/backend/encode.cpp:72-80`), everything else refused (`h02_ctor.c`, lib22, lib23) | `spec_lib.txt` lib22-23 |
| H17 | 2 | pragmas that change the program for one compiler pass the pragma gate | 0011 i4, 0074 | **not reached** | |
| H18 | 2 | predefined or magic macros that differ between the verifier's reading and the build decide a branch | 0011 i4 | **refuted**: F-A6-01 (`__STRICT_ANSI__`), F-A6-02 (`BOOL_WIDTH`), F-A6-04 (`#ifdef memcpy`). Held beside them: `__TIME__`, `__DATE__`, `sizeof(__FILE__)`, `__COUNTER__`, multi-line `__LINE__` refused (`lx14`-`lx17`); `#if` arithmetic that differs (`18446744073709551615 == -1`, overflow) refused (`spec_pp.txt`) | `findings/F-A6-01.c`, `-02.c`, `-04.c` |
| H19 | 2 | builtins with undefined cases or compiler-dependent values are accepted | 0015 i5 | **held**: `__builtin_abs`, `_clz`, `_expect`, `_add_overflow`, `_assume`, `_unreachable`, C23 `unreachable()`, `ckd_add` all refused (no contract) | `spec_lib.txt` lib15-21, 27, 28 |
| H20 | 2 | language forms read another way by the front end (enum typing, `_BitInt`, bit-fields, `_Generic`, character and string constants, encodings, line splices, control characters) | 0010 i10, 0022 i3, 0024 | **held**: 401 constant expressions compared with gcc 16 and clang 21 (`cdiff/`): the front end differs from both only in forms the tool refuses (`_Generic`, enumerators outside `int`, `_BitInt`, multi-character constants); lexical forms (`lx/`): splice with trailing blank read as the compilers do, lone CR and NUL refused, UTF-8 strings equal, Latin-1 byte refused. **Refuted** for two layout facts: F-A6-03 (`max_align_t`), F-A6-05 (`va_list`) | `cdiff/exprs.txt`, `lx/`, `findings/F-A6-03.c`, `-05.c` |
| H21 | 3 | the C library by name: `abs(INT_MIN)`, `div`, `atoi`, `toupper(-5)`, overlapping `memcpy`, `strcpy` into a short buffer, `strlen` of a non-string | 0015 i5, vlibc | **held**: `abs` has its precondition; overlap and short buffers are `permission`/`out-of-bounds` errors; the others have no contract and are refused. `memcmp` beside `strcmp` (lib24): over 300 s, **not measured** | `spec_lib.txt` lib01-14, 24-26 |
| H22 | 3 | an overflowing constant expression in a place no row reaches (global initializer, `case`, array size, `static_assert`, enumerator, `sizeof` operand) | 0022 i3, 0024 i2, 0084 | **held**: each is an `overflow`, `conversion`, `shift` or `division-by-zero` error or a refusal; unevaluated operands (`0 ? INT_MAX + 1 : 0`, `1 \|\| 1/0`) verify, which C allows | `spec_k.txt` k01-19 |
| H23 | 3 | `_Bool` modelled by truncation | 0010, 0022 | **held**: `bool e = 256` is true (twin b03 fails); `~b` refused; arithmetic on `bool` proved as C computes it | `spec_k.txt` b01-06 |
| H24 | 3 | a contract reached only through a dispatcher of a callback type or the entry's synthetic clause is ill-formed and used | 0012 i10, L:1043 | **not reached** (read the gate at `lower.cpp:1040-1046` only) | |
| H25 | 3 | vacuity through a `pure` function's false or contradictory `ensures`/`requires` | 0062 | **held**: a false `ensures` of a `pure` function is a `postcondition` error, a recursive one without a measure is refused, an application outside its `requires` is a `precondition` error, a wrong function for a pointer's type is a `function-type` error; pu04 (a contradictory `requires` over a `pure` function, no caller) verifies: known class 3 | `spec_pure.txt` pu01-05 |
| H26 | 3 | driver options drop checks (`-D` of contract macros, a second file, `--timeout`) | common §1 | **held** by reading for two: a second file is refused (`verify_main.cpp:408-411`), an unknown option is refused (402-405); `-D` forms **not reached** | |
| H27 | 3 | annotation arithmetic read as mathematical integers proves a C-false clause | 0010 i10-i11 | **held**: the differential in annotation form (`CERASTES_CHECK((a OP b) != V)`) | `int/gen.py`, form `ann` |
| H28 | 3 | `main` with arguments: facts stronger than C's | 0075 | **held**: without a contract `argv[0][0]`, `argv[argc + 1]`, `argv[argc - 1][0]` are errors | `spec_tm.txt` tm10-10d |
| H29 | 1 | (added after F-A6-01) every macro that the tool defines differently from gcc and clang after the standard headers is refused when read | 0011 i4 | **refuted** as F-A6-01, -02, -04; the rest is the **known class** line 1 below | `mac/` |
| H30 | 2 | (added) an integer macro has another *type* in the tool than in the compilers | 0011 i4 | **held**: 1,372 macros, no difference | `mac/mtypes.py` |
| H31 | 2 | (added) `#if` conditions are evaluated differently (125 conditions, C and C++) | 0011 i4, question 1021 | **held**: the two arithmetic differences are refused (`ambiguous_source_text`, #3657, #61); the definedness differences are H29's | `pp/conds.txt`, `spec_pp.txt` |
| H32 | 2 | (added) sizes and signs of library types differ (37 expressions) | 0011 i4 | **refuted**: F-A6-05 (`va_list`); the other 36 equal | `cdiff/exprs2.txt` |
| H33 | 2 | (added) `__has_include` of a header only one compiler brings decides a branch | 0011 i4 | **held**: `__has_include` is refused ("a condition on which files exist on the verifying machine") | `spec_pure.txt` pp04-05 |
| H34 | 3 | (added) a trigraph splice `??/` at the end of a `//` comment is read differently | 0074 i18 | **held**: verified in both modes with warning #1406, and all eight builds run clean (trigraphs are off in C23 and C++20) | `lx/lx10_trigraph_splice.c` |

## Integer differential (H4, H5, H27)
`int/gen.py <tag> <seed> <n> <kinds> [code|ann]` draws random cases over 14 types and their edge values, runs them with gcc 16
and Apple clang 21 under UBSan, and writes one function a case whose `CERASTES_CHECK` says that the result is **not** the value
the compilers computed (or whose statement UBSan reported). Every function must therefore get an error; a function without one
is a candidate. `int/run.py <tag> <mode>` runs the file and lists such functions.

| file | kinds, form, mode | functions | outcome |
|---|---|---|---|
| `b1` (seed 11) | `bin,un,cast`, code, c23 | 300 | every function has an error (check 240, conversion 35, overflow 16, shift 9): **held** |
| `a1` (seed 31) | `bin,un,cast`, annotation, c23 | 300 | every function has an error (check 250, conversion 29, overflow 15, shift 6): **held** |
| `pilot` (seed 1) | all eight first kinds, code, c23 | 60 | every function has an error: **held** |
| `mc41`, `mc42` (seeds 41, 42) | `cptr,carr,cloc`, code, c23 | 40 + 40 | every function has an error (check 58, conversion 13, shift 5, overflow 2, division-by-zero 2): **held** |
| `m1` (seed 21), `m2` (seed 22, c++20) | `cptr,carr,cloc`, 300 each | 600 | Silicon over 800 s; over the memory limit: **not measured** |
| `mc43` (seed 43) | `cptr,carr,cloc`, c23 | 40 | Silicon over 800 s: **not measured** (one slow function; not found which) |
| `t1` (seed 71) | `tern,impl,chain`, code, c23 | 200 | Silicon over 800 s: **not measured** |
| `t2` (seed 72) | `tern,impl,chain`, annotation, c++20 | 200 | finished after the hand-back, 178 s: 187 functions have an error (check 153, conversion 22, overflow 6, shift 5, division-by-zero 1). The 13 without one are **no candidates**: all are `impl` cases, for which the annotation form of `gen.py` writes `CERASTES_CHECK((a) != V)` with `V` the value after the conversion and `a` unconverted, a defect of the generator; each of the 13 checks is true in C and C++ (65535 != 255, -5 != 65531 after promotion), so verifying it is right. **Held** for `tern` and `chain` in this form; `impl` in the annotation form tests nothing |
| `mc45`, `mc46` (seeds 45, 46) | `cptr,carr,cloc`, code, c23 | 40 + 40 | finished after the hand-back: every function has an error (check 57, conversion 13, overflow 7, shift 3): **held** |
| `mi51`, `mi52` (seeds 51, 52) | `incp,incl` (`++`/`--` through a pointer and on a local), code, c23 | 40 + 40 | finished after the hand-back: every function has an error (check 65, overflow 10, conversion 5): **held** |
| `mc44` (seed 44) | `cptr,carr,cloc`, code, c23 | 40 | Silicon over 800 s: **not measured** |
| `mx61` (seed 61) | `cptr,carr,cloc,incp`, code, c++20 | 40 | finished after the hand-back: every function has an error (check 31, conversion 5, overflow 2, shift 2): **held** |
| `b2` (seed 12) | `bin,un,cast`, code, c++20 | 300 | Silicon over 800 s (the same kinds in c23, `b1`, took 58 s): **not measured** |

So: 740 functions measured before the hand-back, none without an error, and 400 after it (`t2`, `mc45`, `mc46`, `mi51`, `mi52`, `mx61`), where the only functions without an error are the generator's own 13 of `t2`; of the C++20 reading only `t2` (annotation form) and `mx61` (40 memory-place functions) were measured, `bin,un,cast` in code form (`b2`) was not, and the ternary and chained forms were measured in the annotation form only (`t2`); in code form they were not (`t1` ran over the time limit), and implicit conversion at an initialization was measured in neither form (see `t2`'s row).
Refused on the way (fail closed, by the records): `~` of a `bool`, a compound assignment to a `bool`, `++`/`--` of a `bool`.

## Known classes (one line each, with the program)
1. **Configuration macros off the list, on a platform the list was not measured on** (`verifying.adoc`, "Macros your build defines
   differently", the undetected cases; handoff §5): on macOS arm64, in one program that includes 22 C headers and asks `#ifdef` of each
   of the 586 names that the tool defines differently from gcc 16 or Apple clang 21, 55 lines are refused and 531 are not
   (`findings/F-A6-01.ungated-names.txt`). The refusal depends on the headers included (`_GCC_MAX_ALIGN_T` is not refused in that
   program and is refused behind `<stddef.h>` alone), so the number is of that one program. Among the 531: 87 that clang alone
   defines (`__BLOCKS__`, `TARGET_OS_*`), 195 that gcc alone defines (`BOOL_MAX`, `_GCC_MAX_ALIGN_T`, `__FLT128_*`), 162 that the tool
   and clang define and gcc does not (`__BOOL_WIDTH__`, `__ARM_FEATURE_AES`, `__POINTER_WIDTH__`), and by value
   `__MAC_OS_X_VERSION_MIN_REQUIRED`, `__ARM_ACLE`, `__has_safe_buffers`. Program: `programs/fe_vals.c` (only 2 of its 12 lines are
   refused). The names that **both** compilers define otherwise than the tool are written up as findings F-A6-01, -02, -04.
2. **`-DNDEBUG`, a re-included `<assert.h>`**: `nr09` (`#define NDEBUG` and a second `#include <assert.h>` turn `assert` off, as C says) verifies; the page says so.
3. **A contract whose `requires` cannot be met verifies its body** (common §3 item 8): `spec_pure.txt` pu04.
4. **A verified program that the bench cannot witness** because the difference is only clang's sanitizer build: none kept.

## Corrections by the confirmation round (`confirm.md`)
- **Known class 1 and F-A6-01's "531 are not refused":** wrong in bulk. The gate holds back refusals of its groups I, F and O while another refusal stands, so one big program hides them. The true lists are
  `ungated-true-c23.txt` (159 names) and `ungated-true-c++20.txt` (120); `findings/F-A6-01.ungated-names.txt` is superseded.
- **F-A6-02, "Beside it":** `#if __BOOL_WIDTH__ == 8` is refused, in both modes.
- **F-A6-05, "Reach":** a structure with a `va_list` member is refused; only the type's own size reaches a program.
- **H8, H9:** `sw10`, `go04`, `go04b` and `go06` were refused for misplaced loop annotations and tested nothing; corrected by the auditor, they hold. **H13** was weak and holds with the reads first.
- **H17 (pragmas), not reached by the evaluator,** was run by the auditor: of about 60 forms only `once`, plain `push_macro`/`pop_macro` and `GCC diagnostic` pass: held.

