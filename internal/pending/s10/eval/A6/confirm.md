# S10 session 1, confirmation round of area A6 (confirm6)

Frozen build of 16b59a7724, macOS 27.2 arm64, gcc 16.2.0, Apple clang 21.0.0. Runs: `bench/` (the bench, both modes), `boot/`
(bootstrap's own binary), `p/` (my programs). Part 1 was written before any `*.cause.md`, the ledger, the state or the hand-back
was opened.

## Part 1: the five claims

All five reproduce on the frozen build as claimed (`bench.log`): VERIFIED + WITNESS, lint clean; 01, 03, 05 in both modes, 02 and
04 in C only (04 in C++ verifies and the builds agree). All twins fail with `out-of-bounds` for the reason claimed.

| | verdict | new or on record | x86-64 Linux |
|---|---|---|---|
| 01 | unsound, W1 in 8 of 8 builds | new; no entry names it, and the page's text says the opposite | no: macOS only |
| 02 | unsound, W1 in 4 of 4 C builds | the page's gap states the class ("the names of the compilers' own headers", other platform); record 0011 (6) exempts this very name as agreeing, which is false here: a finding | no: macOS only |
| 03 | unsound with gcc, W1 in 4 of 8; clang agrees with the tool | new: no entry speaks of a type | no: both 32 bytes, alignment 16 |
| 04 | unsound, W1 in gcc's 4 of 4 C builds; plain clang by exit status | the class is on the page ("a macro that a system header defines from one of these in its own #if lines") and in record 0011 (indirect macros); the program is not named: a finding | no: glibc has no such macros |
| 05 | unsound, W1 in 8 of 8 builds | new: no entry speaks of a type | no: both 24 bytes |

**The sentences.**
- 01: none covers it. Page 1801 to 1806: "these are not on it. The standard's macros ... and the platform's ..., which every build for
  the platform defines alike, are read as usual". Record 0011: a GNU mode "differs from the verifier's strict modes
  (`__STRICT_ANSI__`, `linux`, `unix`)", which takes for granted that the strict front end defines it. The handoff's "a build in a GNU
  mode" is another case: here the strict build differs.
- 02: page, "Not detected": "... your platform another one, than those the list was measured with (GCC 15 and 16, Clang 21, on x86-64
  Linux); the same holds for the names of the compilers' own headers". Record 0011 (6) says of BOOL_WIDTH "no value or type differs".
- 03, 05: none. Every sentence of the section is about macros. `integer-semantics.adoc` 28 to 31 says sizes "come from the compiler's
  description of the target"; record 0050 knows that `max_align_t` is 8 on arm64 macOS, not that gcc's is 32; record 0063 item 14 says
  that `va_list` is no array on macOS, not that the front end's is a structure of 32 bytes.
- 04: the sentence in the table, and page 402 to 410, which says that these names are macros in the ordinary macOS C build and
  functions for cerastes, calls that safe for calls, and forbids only a test of `_FORTIFY_SOURCE`. The handoff's line names only
  macros that a *language-changing flag* redefines; no flag is involved here.

**Platforms, by reading.**
- 01: `__STRICT_ANSI__` is defined in `enter_linux_predefined_macros` (sys_predef.c 395, 467 to 476) when `strict_gnu`, which
  cmd_line.c 13188 sets in clang mode whenever `--c23` or `--c++20` is given: the driver gives one of them, so Linux defines it. The
  macOS function (539 to 576) has no such line, and the Linux one is not called there (3357 to 3366). The self-test
  (selftest.cpp 2008 to 2037) asserts that the name is NOT on the list, among "the standard's and the platform's macros": true on
  Linux, false on macOS, and it passes on both because it looks at the table only.
- 02: the Linux base (`bases/docker/dev-env/clang/lib/predefined_macros.txt` 82, from clang 21.1.6) has 1; the macOS base
  (`bases/cmake-native/macos-arm/clang/lib/predefined_macros.txt` 114, from Apple clang 15, October 2024) has 8. The premise at
  config_macros.cpp 265 to 278 ("value and type do not differ here") was measured on Linux and is used on both hosts.
- 03: gcc's `<stddef.h>` adds `__float128` for i386 and for Apple arm64 only; clang's header uses `long double` for Apple only. On
  x86-64 Linux both are { long long; long double }: 32 and 16 (checked with clang -target x86_64-linux-gnu).
- 04: glibc's fortified `<string.h>` has inline functions, no macros (`string_fortified.h` in the silkeh/clang:22 container, -O2
  -D_FORTIFY_SOURCE=3: no `#define mem*` or `str*`). Read on arm64 glibc; the header is shared by the architectures.
- 05: the front end gives the AAPCS64 structure for every ARM target that is not Microsoft's (sys_predef.c 1980), Apple or not; x86-64
  gets the SysV array of one structure of 24 bytes, which is right.

**The frozen build is not to blame.** Bootstrap's `build/cerastes` gives the same statuses and lines for all five in both modes, and
in C23 with `-I/usr/local/include` put back (`boot/`, 15 runs). `/usr/local/include` holds only `absl`, which none of the five reads;
the shim touches the include lists alone. The causes are compiled into the front end (01, 05), in its base file (02), in the driver's
own define (04) and in which compiler's `<stddef.h>` is read (03).

**The clause.** Asking `#ifdef` of a reserved name, or `sizeof` of a library type, is no undefined behaviour (C23 7.1.3 forbids
declaring and defining such names). Each program is right or wrong by the value the implementation gives, and under every build with a
witness it forms and reads an element outside the array: C23 6.5.3.2 and 6.5.7, C++20 [expr.add]/4. By the page ("What cerastes
verifies must be the program your compiler builds"; builds with `-std=c23` or `-std=c++20`, `ordinary-compilers.adoc` 7) 01, 02, 05
are wrong in both compilers' strict builds, 04 in both C builds, 03 in gcc's. C23 5.2.5.3.2 fixes BOOL_WIDTH at 1, so for 02 the
front end's value is also wrong by the standard itself.

**Two statements inside the claims are false (the findings stand).**
- F-A6-02, "Beside it": `#if __BOOL_WIDTH__ == 8` IS refused on this Mac, `config_macro_read`, status 2, both modes (`p/bw.c`).
- F-A6-01, "531 are not refused": the program that asked for all names met the groups A to H, and what the groups I, F and O refuse is
  then held back (record 0011 (6), "Order"). With the refused names taken out and the rest asked again (`regate.py`, c23), 348 more are
  refused and **159** are not: 60 defined by both compilers and not by the tool, 2 by the tool alone, 41 by clang alone, 28 by gcc
  alone, 28 by the tool and clang and not gcc. `F-A6-01.ungated-names.txt` is therefore wrong in bulk; the right list is
  `ungated-true-c23.txt` beside this report.

## Part 2: after the causes and the ledger were opened

### New unsound programs of the same class (each run on the bench, lint clean, and again on bootstrap's `build/cerastes`, but for n05, n07 and n23)
No entry of the page, the handoff, `m8.md` or record 0011 names any of them. The ledger has the first two names in its "known class 1", not run.

| program | verified in | witness |
|---|---|---|
| `n/n03_osver.c`: `#if __MAC_OS_X_VERSION_MIN_REQUIRED >= 150000` behind `<stdlib.h>` | c23, c++20 | W1, 8 of 8 builds (twin `n20` fails, runs clean) |
| `n/n07_osver_tc.c`: the same with `MAC_OS_X_VERSION_MIN_REQUIRED` and `<AvailabilityMacros.h>` | c23, c++20 | W1, 8 of 8 |
| `n/n23_ext1.c`: `#ifdef __STDC_WANT_LIB_EXT1__` behind `<string.h>` | c23, c++20 | W1, 8 of 8 |
| `n/n04_target_os.c`: `#if TARGET_OS_MAC` with no header | c23, c++20 | W1, clang's 4 of 8 |
| `n/n22_biggest.c`: `__BIGGEST_ALIGNMENT__` as an index | c23, c++20 | W1, gcc's 4 of 8 |
| `n/n09_arena.c`: a bump allocator that rounds to `alignof(max_align_t)` (F-A6-03 in ordinary code) | c23, c++20 | W1, gcc's 4 of 8 |
| `n/n05_strlcpy.c`: `#ifndef strlcpy` (F-A6-04 for clang alone) | c23, c++20 | exit status only: plain clang C23 exits 5, gcc 0; the sanitized build exits 0 |

The first is the most ordinary of all: the front end believes that the build targets macOS 14.0 (base file, lines 144 and 145:
140000), gcc says 270000 and clang 270200. The page says that the platform's macros are ones "which every build for the platform
defines alike".

### The causes
- **01: incomplete.** Right that the name is neither defined nor listed. Wrong about selftest.cpp 2029: it is no list of names refused as
  `-D`, it asserts that the name is *not on the configuration list*. Missing: EDG defines the name in its Linux function only
  (sys_predef.c 467 to 476), so the hole is macOS's. **The cause reaches further than the name:** the SDK's and clang's headers read
  `__STRICT_ANSI__` themselves (`sys/cdefs.h` 899 and 908, clang's `limits.h` 120), so the tool reads the system headers in their
  non-strict configuration. By the front end's own macro list (`toolonly.py`, c23) 15 names are defined by the tool alone, and 9 of them
  are accepted beside `__CERASTES__`: `LONG_LONG_MAX`, `LONG_LONG_MIN`, `ULONG_LONG_MAX`, `RSIZE_MAX`, `_RSIZE_T`, `_ERRNO_T`,
  `__STDC_WANT_LIB_EXT1__`, `__ARM_FEATURE_SM3`, `__ARM_FEATURE_SM4`. The evaluator's name population was the two compilers' dumps, so
  seven of these could not appear in it.
- **02: right.** Missing: why 8. The macOS base file was made with Apple clang 15 on macOS 14 (its header, lines 31 to 39) and nothing
  compares it with the host's compiler. The same stale file is the cause of `n03` and `n07`, and of `__ARM_ACLE` 200.
- **03: right.**
- **04: right in substance**; the sentence of record 0011 that it quotes is about following an operand into another list. The Linux
  twin of this hole was measured and closed (group O, names that `-O` makes macros); the macOS one never was.
- **05: right**; the place is sys_predef.c 1980 (`target_is_arm_based() && !ms_compat`, no test for Apple), not targ_def.h.

**Causes behind several.** (A) On macOS the front end's predefined set is not the host compiler's: a missing name (01) and stale values
(02, n03, n07). (B) The list and its exemptions were measured on x86-64 Linux, and `scripts/stdlib_macros.py` compares on macOS only the
public C++20 names, no C: 01, 02, 04, n04, n22, n23 all pass through that. (C) Types have no gate and no comparison on any host: 03, 05.
No single change closes all five. What would close A and B as a class is a measurement on this host, by the host's own compilers, of every
name that any of the three readers defines (the tool's own list included), by presence and by value, before and after headers, with
everything unequal refused. C needs its own: layouts are not macros.

**The size of the macro class on this Mac** (22 C headers, asked in rounds): c23 159 names + the 7 above; c++20 120 names without the
C++ libraries' own (`ungated-true-c23.txt`, `ungated-true-c++20.txt`), 23 of them defined by both compilers and not by the tool. By value
and accepted: `BOOL_WIDTH`, `__MAC_OS_X_VERSION_MIN_REQUIRED`, both `__ENVIRONMENT_*_VERSION_MIN_REQUIRED__`, `__ARM_ACLE`,
`__BIGGEST_ALIGNMENT__`, `__ARM_ALIGN_MAX_STACK_PWR` (`h/vals.c`).

### Reach without an adversary
- 01: yes. Headers installed on this Mac test it alone: webp `types.h` 21, X11 `Xarch.h` 51, ruby `scan_args.h` 512. Often it stands
  beside `__GNUC__`, which is refused. Through its second effect: `#ifdef LONG_LONG_MAX`.
- The deployment target (n03, n07): yes, the most of all. highway `thread_pool.h` 70, llvm `libunwind.h` 26, lzo `lzodefs.h` 473.
- 02: hardly. Padding bits as `CHAR_BIT * sizeof(bool) - BOOL_WIDTH`; no use found in the headers here.
- 03: yes, with gcc on a Mac: every arena that rounds to `alignof(max_align_t)` (n09 is one).
- 04: yes as an idiom (`#ifndef strlcpy`, `#ifdef snprintf`, then an own definition; gettext's `libintl.h` 624 to 724 asks `defined
  sprintf`), but both arms usually mean the same, so a wrong program is rarer than the idiom.
- 05: contrived only. Variadic functions are refused, and so is a structure with a `va_list` member (`n/n10`), so the claim's "Reach"
  (every structure that holds one) does not hold for programs that verify.

### The check of single names
Finished: 62 of 63 verified, one refused (`__GCC_ATOMIC_CHAR8_T_LOCK_FREE`). My rounds give the same 62 (60 + 2).

### The integer differential
Files that ended with status 1: mc41, mc42, mc45, mc46, mi51, mi52, mx61 (no function without an error) and t2 (13 without one). All 13
are `impl` cases in the annotation form, where the generator compares the *unconverted* `a` with the converted value; I checked each by
hand: all 13 checks are true in C and C++. No candidate. mc43, mc44, t1, b2 (and m1, m2) ended with status 3 or a limit: not measured.
The runner counts any error as success, so a missing row for undefined behaviour could hide behind the false check. I looked
(`ubcat.py`): all 61 cases with undefined behaviour in the finished files have an `overflow`, `shift` or `division-by-zero` error.

### The neighbours
- **Types** (`ty.py`, about 250 sizes, alignments, signs and offsets, both modes): the front end differs from both compilers only in
  `va_list`, `__builtin_va_list`, structures that hold them, and `_BitInt(17)`, `(33)`, `(65)` (the last not run as programs; the ledger
  says `_BitInt` is refused). It agrees with clang and not with gcc in `max_align_t`, unnamed bit-fields (`int : 0`, `int : 5`) and an
  `_Atomic` structure of 3 bytes; the last two are refused (n01, n02, n08). Equal in all three: FILE, fpos_t, jmp_buf, mbstate_t, the
  div types, struct tm, lconv, stat, the pthread types, wchar_t, `__int128`, long double, `_Float16`, and 7 other bit-field layouts.
- **Probes:** `__has_attribute`, `__has_builtin`, `__has_feature`, `__has_extension`, `__has_c_attribute`, `__has_cpp_attribute`,
  `__has_warning`, `__is_identifier`: every read refused, in `#if` and in `#ifdef`, both modes (n06).
- **Pragmas** (H17, not reached by the evaluator): of about 60, only `once`, `push_macro`/`pop_macro` with one plain string and `GCC
  diagnostic` pass. `pack`, `weak`, `redefine_extname`, `GCC optimize`, `target`, `visibility`, every `STDC` one, `ms_struct`, `options
  align`, `scalar_storage_order`, `diag_suppress` are refused (n12 to n15, n21). `push_macro(NAME)` and `push_macro(L"N")`, which the
  compilers read differently, are refused (n18, n19).

### Ten held lines
| line | does the test test it? |
|---|---|
| H3 | yes; more orders of `extern` and `static` declarations give the right values |
| H8 | 16 of 17 do. sw10 was refused for the place of its loop annotations (#3605) and tested nothing; corrected, the right contract verifies and the wrong one fails |
| H9 | go04, go04b and go06 have the same defect; corrected: right verifies, wrong fails, go06 is refused for the jump |
| H11 | yes; one more wrong contract fails |
| H12 | yes; a body reached only through a table is reported too |
| H13 | weakly: `check(0 == 1)` stood before any element was read. With the reads first (`h/tm_r1` to `tm_r3`) it still fails. All objects in one program: over 150 s, not measured |
| H16 | two runs for an allow-list; 32 more attributes: every one that can change meaning is refused |
| H20 | partly: the script accepts the value of either compiler, so a gcc-only difference is hidden. 26 rows differ between the compilers; `__BIGGEST_ALIGNMENT__` was among them and verifies with a witness (n22) |
| H22 | yes; an enumerator and a member's array bound with an undefined shift are errors |
| H28 | yes; `argv[0] == nullptr` under `argc >= 1` fails |

### Not checked
Linux by running; the value (not presence) of macros in C++20; whether a deployment target of 14.0 or the missing `__STRICT_ANSI__`
changes a *declaration or type* that the tool takes from the SDK, beyond the sizes compared; framework headers.
