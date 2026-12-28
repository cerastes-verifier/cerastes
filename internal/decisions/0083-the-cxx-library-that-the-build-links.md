# 0083 — The C++ library that the build links

- **Status:** **filed** (2026-12-28, the C++ library row, session 1, before any code of the row: invariant 6), written
  from §2 of the plan `.claude/plans/cxx-library.md`, which the owner approved on 2026-12-26, after Step 0 and the
  advisor's read (Fable): `internal/pending/cxx-library/s1/` (`edg-backend-A-report-1.md`, `il-analyst-report-1.md`,
  `advisor-report-1.md`, `step0/`). From its filing on it wins over the plan. The owner's answers: 2101 to 2106, 2120 to
  2123, 2125, 2032 (a). Settled by the planner for his review: 2108 to 2119, 2124; by the 15-minute rule: 2126, 2127, 2130, 2137, 2141, 2144, 2146;
  by the advisor: 2131 to 2136; by counsel's proposal: 2139.
  **What differs from the approved text:** item 4's forwarder has another text than the one that 2123 rested on (2131),
  it adds something only when libstdc++'s own `<cstdlib>` was read (2139), the headers take less from `<stddef.h>` (2126) add nothing where the platform's was not read (2141) and keep the functions' types (2144), and its check compares every macro; item 1 makes rows only for measured
  versions (2133); item 3 accepts only an answer that is a row of the table (2132); item 5 refuses a unit that reads two
  libraries (2134); item 6 measures its list of switches (2136); item 7 speaks of macros (2032) and keeps
  `library_class_in`; item 8 keeps a check of the macros (2135); item 10 is new (2127).
- **Parts and sessions:** T (items 1, 2: the table and `--stdlib=`) and P (item 4: vlibc's forwarder) in session 1; W
  (the default of item 2, items 5 and 8) in session 2; S (item 7) in session 3; C (item 3) and B (item 6) in session
  4. **Until a part's commit, the older records are what cerastes does.** In particular Linux reads libc++ by default
  until session 2, and record 0020's refusal of a library class's size stands until session 3.
- **Amends,** each with the commit of its part: 0011 items 2 and 3 (items 1 to 3 here), item 4 (item 8 here), item 9
  (item 5 here) and item 4's "Not on the list, on purpose" (item 10 here); 0046 items 2 to 4 (item 4 here); 0020, "Amendment (2026-12-26 ...)", item 6 (ended by item 7 here);
  0084 C1's "one excuse by position" (item 7 here); 0001, 0030 item 3, 0031 item 3, 0053 item 1 (item 8 here). No
  `inhale`, no axiom, no new category; `src/vir` and `src/viper` do not change.

## Context

cerastes reads libc++ on every platform; on Linux through a wrapper `clang++-21 -stdlib=libc++` (record 0031 item 3,
chosen because macOS has libc++ and the goldens name `std::__1`). An ordinary Linux build, by g++ or clang++, reads
and links libstdc++. What a program takes from the library's headers is then another library's:

- **a size:** `sizeof(std::string)` is 24 here and 32 in the program; `char a[32] = {}; a[sizeof(std::string)] = 7;
  return a[24];` verified with 7 (question 1615; refused since as a stopgap);
- **a type or an enumerator:** `std::messages_base::catalog c = 3000000000;` (1617, open);
- **a macro:** behind `#include <string>`, `LC_ALL` is a macro of libstdc++'s headers and not of libc++'s, so
  `#ifdef LC_ALL` takes the other arm (2032, open; unsound in `main`).

**Measured at the planning** (`internal/pending/cxx-library/planning/README.md`) and again by session 1's Step 0
(`internal/pending/cxx-library/s1/`): the front end reads every standard header of libstdc++ 16 and 15 alone without
an error or a warning; of 598 compile-time values 79 differ between libc++ 21 and libstdc++ 16, none between
libstdc++ 15 and 16, none between clang and g++ over one libstdc++; read as static assertions the front end gives
every row the compilers' verdict over libstdc++. Step 0 added 350 values (strings of the five character types) and
libstdc++ 14, with the same result. Between libstdc++ 15 and 16 the values agree and the public macros do not (item 7;
the planning counted 457 names over one file that includes everything, Step 0 738 and 257 header by header).

So the front end is not the obstacle. What is missing is a statement of which library is read, a way to choose it,
and a success line that names it.

## Decision

1. **The library is a fact of the installation, chosen per run.** Bootstrap asks the emulated clang for the search
   list of each C++ library it finds, with EDG's own scrape tool as today: libc++ (`-stdlib=libc++`), libstdc++ as
   clang selects it, and libstdc++ of every other GCC installation that clang lists and that has headers
   (`--gcc-install-dir=`). Each row has the library's name, its major version (the compiler's own `_GLIBCXX_RELEASE`
   or `_LIBCPP_VERSION / 10000`, asked with `-dM -E`), the directories that are the library's (those not in the C
   list) and the whole list. The table is compiled into the driver (0011 item 3). macOS has one row, the SDK's libc++.
   *(2133)* **A row of libstdc++ is made only for a major version that the project measures** (the GCC majors of
   `scripts/ci_toolchains.toml`: 14, 15 and 16 today); another major gets no row, and bootstrap says so. libc++ keeps the
   rule it has: the version of the clang that bootstrap accepts.
2. **`--stdlib=`** takes `libstdc++`, `libstdc++-<N>` or `libc++` (0011 item 2's list amended). Plain `libstdc++` is
   the installation that clang selects (the newest; every program loads its `libstdc++.so.6`). The default is
   `libstdc++` on Linux (from session 2; `libc++` until then) and `libc++` on macOS. Refused with exit status 2 and
   the list of what is installed: another word, a library or version without a row, `libstdc++` on macOS, the option
   for a C program, the option twice.
3. **`--compiler=<program>`** (C++ only; 0011 items 2 and 3 amended: the one tool that a user names per run, found on
   `PATH` unless its name holds a `/`). The driver runs it once (`-x c++ -std=c++20 -E -dM -v -`, the one line
   `#include <version>` on its standard input, `-stdlib=` when item 2 named a library without a version; 10 s; its
   own process group). `-stdlib=` is passed only when `--stdlib=` stands on the command line; the default is not "named"
   (g++ refuses the flag with either library's name). The search list is read from its diagnostics, the version macro
   from its output, which must hold exactly one of the two version macros, the named library's if one was named. **The
   compiler's own directory is the first entry that holds `stdarg.h`; the entries before it are the library's:** at
   least one, each existing, the first holding `cstddef`. The entries after it must be cerastes's C directories after
   cerastes's own resource directory, in cerastes's order. Anything else is refused: a program that cannot be run,
   exits with an error or answers nothing, no library entry, another tail (a sysroot, `-m32`, a cross compiler), a
   version in `--stdlib=` beside it. The front end still emulates clang 21; what a g++ build defines otherwise *as a
   compiler* stays 0011 item 4's.
   *(2132)* **The library's entries must be, as canonical paths and in order, the library directories of one row of the
   table:** `--compiler=` chooses a row by asking. A library that no check of items 4 and 7 ever ran on is refused.
   *Stated:* the compiler is asked without the build's own options and in cerastes's environment; what a build adds
   (`-stdlib=`, `--gcc-install-dir=`, `-isystem`, `-I`, `CPLUS_INCLUDE_PATH`) is not seen.
4. **The search order does not change; vlibc changes so that every route ends in the shim and adds nothing.**
   (a) *(2131, 2139)* The shim directory gets `cstdlib` with exactly these directive lines:

       #ifdef _GLIBCXX_CSTDLIB
       #include_next <cstdlib>
       #else
       #include_next <cstdlib>
       #if defined(_GLIBCXX_CSTDLIB) && defined(_STDLIB_H)
       #ifndef VLIBC_CSTDLIB
       #define VLIBC_CSTDLIB
       #ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
       #include <stdlib.h>
       #else
       #define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
       #include <stdlib.h>
       #undef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
       #endif
       #endif
       #endif
       #endif

   *The event, not a name:* the shim is read only when libstdc++'s own `<cstdlib>` has just been read, which is when its
   guard goes from undefined to defined, and when the platform's `<stdlib.h>` has been read (glibc's guard), by it or
   before it. Then the shim's own read of that header is empty and only the contracts are new. *Both are needed:* a
   program that undefines `_GLIBCXX_HOSTED` (after `<version>`) sends the library's text into its freestanding branch,
   which reads no `<stdlib.h>`, and without the second test a wrong program verified. (The library's own test of that
   macro cannot stand here: it reaches `__STDC_HOSTED__`, which no verified file may read, 0011 item 4.) A program that defines the guard itself gets what its
   build gets: nothing. (As first filed the shim was read in every case, and with `#define _GLIBCXX_CSTDLIB` or `#define
   _LIBCPP_CSTDLIB` before `<cstdlib>` a wrong program verified. A test of a name such as `EXIT_FAILURE` in its place
   passes a program that defines that name too.) Under libc++ the forwarder adds nothing and need not: libc++'s
   `<cstdlib>` includes `<stdlib.h>` by name and so reaches the shim.
   A program that defines `VLIBC_CSTDLIB` still reads the library's `<cstdlib>` and loses only the contracts. The macro
   `_GLIBCXX_INCLUDE_NEXT_C_HEADERS` is libstdc++'s own, by which its `<cstdlib>` passes through its `stdlib.h` wrapper:
   that `<cstdlib>` says `#include_next <stdlib.h>` and so passes a first-placed shim by, and without the macro the
   forwarder would read the wrapper's `using std::abs;` for a program that wrote only `<cstdlib>` (`sizeof(abs(1L))` 8
   here and 4 in the build). The forwarder defines and undefines it only when it is not already defined, so it never
   undefines what the program or an outer header defined.
   (b) `stdlib.h` and `string.h` of the shim do their `#include_next` before their guard, so that a later `<stdlib.h>`
   still reaches the library's wrapper. *This also closes an older hole:* a guard of vlibc's that the program defined
   (`#define VLIBC_STDLIB_H` before `<stdlib.h>`) used to cut the platform's header off for cerastes alone, and `#ifdef
   EXIT_FAILURE` verified the wrong arm; it now gives the platform's header and no contract.
   (c) *(2126, 2146; unsound and older)* The shim defines no public macro and leaves none of its own behind but its guards. It takes `size_t` alone from
   `<stddef.h>` (`#define __need_size_t` before the include, as glibc's own `<stdlib.h>` does), and its contracts say
   `nullptr`. Until this row it included the whole header, so behind a bare `<stdlib.h>` or `<string.h>` the macro
   `offsetof` (in C23 `unreachable` too) existed for cerastes and for no compiler, and `#ifdef offsetof` verified the arm
   that no build takes; and it defined `NULL` again for a program that had taken it away with `#pragma pop_macro`.
   (d) *(2141)* Each of the two headers adds its part (the lines of (c), `<cerastes.h>`, the declarations) only where the
   platform's header has really been read: `_STDLIB_H` or `_STRING_H` is defined, glibc's guards, or on macOS
   (`__APPLE__`) the SDK's `_STDLIB_H_`, `_STRING_H_`; the header's own guard is defined only there. Until this row
   the declarations stood in any case, so a program that made the library's wrapper pass the platform's header by (a
   `#define` of the wrapper's guard, an `#undef` of `_GLIBCXX_HOSTED`) had `malloc`, `labs`, `NULL` for cerastes alone, and a
   program with a `labs` of its own verified with the wrong overload.
   (e) *(2144; unsound and older, found by Audit P)* **A declaration of the shim's gives the function the type that the
   platform gave it.** In C++ it says `noexcept` on GNU/Linux (`__gnu_linux__`, whose `#undef` cerastes refuses): glibc
   declares all 17 functions so. Elsewhere it says nothing (the macOS SDK declares none). It does so by a helper macro; the
   header saves and restores a program's macro of that name and of the name `noexcept`. Without it the merged type lost
   glibc's `noexcept`, which is part of a function's type in C++: an overload over `long (*)(long) noexcept` was not
   chosen, in a program with nothing unusual in it. The driver suppresses the front end's warning #541, which a program's
   own declaration without `noexcept` then gets (2147; the compilers are silent).
   *Not closed, stated (question 2148):* a program that defines or undefines a reserved name of `<stddef.h>`'s (`#define
   __need_NULL`, `#undef _SIZE_T`) before it includes the header has it changed by the shim's read of `<stddef.h>`, and
   can get `NULL` from it. *Refused, though the compilers take it:* a program's own
   declaration of one of the `<stdlib.h>` functions between a library header that declares it and `<cstdlib>` (#536). The
   lasting way is that vlibc's headers declare the standard functions again for cerastes alone, and need no
   `<stddef.h>`; a vlibc session's.
   *Not closed, stated until session 2 (question 2145; unsound and older, found by Audit P):* vlibc's own names
   (`vlibc_malloc`, `vlibc_abs`, ...) stand behind a bare `<stdlib.h>` for cerastes alone and are not reserved names of
   C. A program that has an overload of one (`int vlibc_abs(long)`) without including a `<vlibc/...>` header itself can be
   verified with vlibc's function in its place. Item 10's recognition of the program's own include closes it.
   *Not closed, stated (question 2130):* a program that defines the platform's own guard itself (`#define _STRING_H`, a
   reserved name) has the shim's part and its build does not.
   *Not closed, stated until session 2 refuses such a declaration (question 2149, the owner's (a)):* after a program's own `extern "C" void abort(void);` in C++ g++ takes `noexcept` out of
   the function's type, clang keeps it, and the front end does the one or the other by function and order. (e) is about vlibc's
   declarations, not the program's.
   *Not closed, stated (question 2150; not the shim's):* `__GNUC_PREREQ` defined as 0 by the program and `<sys/cdefs.h>` read again: the
   platform's own `noexcept` is then another one for the front end than for g++ (Audit P3, item 2; Commit 1 does the same).
   **The property, kept by a check in `check.sh`** (`scripts/shim_fingerprint.py`): after each way of including the header
   cerastes sees what g++ and clang see with only `-I <vlibc>/include`, plus the contracts. The check compares three
   things, in C23 and C++20, over every row of the table: (i) the fingerprint of overloads, guards and the types of every
   function that the shim declares again (their `noexcept` too), front end against g++ and clang; (ii) every macro, reserved names included, of the front end with vlibc's directories against the front
   end without them: a name on one side only, or with another text, is red unless the script lists it with its reason
   (vlibc's guards, the names of `<cerastes.h>`); (iii) the public macros of the front end against both compilers, in both
   directions (listed: `linux`, `unix`, and what item 7 lists). Forms: each header alone and in pairs; a later
   `<stddef.h>`; each guard of vlibc defined first; the pass-through macro defined first; each guard of the platform's and
   of the C++ library's headers defined first; two of these at once, and one of them with `EXIT_FAILURE`.
   `scripts/vlibc_contracts.py` and `scripts/check_vlibc_headers.sh` admit the file `cstdlib`, and the two lines of (c),
   by their exact text and not by name alone. Not covered, fail closed: a header that reaches the C header by
   `#include_next` without `<cstdlib>` (libstdc++'s `bits/std_abs.h`, from `<cmath>`): no contract until the program
   includes `<stdlib.h>` or `<cstdlib>`.
5. **The success line** of a translation unit that read at least one file under the library's directories ends "; built
   with libstdc++ 16" ("libc++ 21"), inside the parentheses, after the sentence on functions defined elsewhere (and
   after what the assembly lane adds there). The version is the row's, and it is checked against the version macro that
   a file under the library's directories defined in this run (that definition, not the macro's last state): a difference
   is an internal error. A unit that read none prints today's line.
   *(2134)* **A unit that read a file under the library directories of another row than the chosen one is refused,** exit
   status 2, at the `#include` line of the program's text that reached it, before the version is compared: the internal
   error is for a table out of date, never for a program. `-I` of a directory that is, or lies under, a library directory
   of any row is refused on the command line.
6. **The build's check.** `<cerastes.h>` defines, in C++, `CERASTES_BUILT_WITH_LIBSTDCXX(major)` as
   `static_assert(_GLIBCXX_RELEASE == (major), "this program was verified with libstdc++ " #major)` and
   `CERASTES_BUILT_WITH_LIBCXX(major)` on `_LIBCPP_VERSION / 10000`, for cerastes and ordinary compilers alike. The same
   assertion tests a closed list of the library's ABI switches where the line stands (2122): a name that the library
   always defines by its value (`_GLIBCXX_USE_CXX11_ABI == 1`, `_LIBCPP_ABI_VERSION == 1`), a name that is undefined by
   default (`_GLIBCXX_DEBUG`, `_GLIBCXX_DEBUG_PEDANTIC`, `_GLIBCXX_PARALLEL`) by its spelling (an undefined name
   stringifies to itself). *(2136)* **The list is completed by measurement before part B** (every name that the
   library's headers test and do not define, set on the command line, against the value probe and the public macros), and
   part B's self-test runs each one. Known beside the names above: libc++'s `_LIBCPP_ABI_BOUNDED_ITERATORS`,
   `..._IN_STRING`, `..._IN_VECTOR`, `..._IN_STD_ARRAY`, `_LIBCPP_ABI_BOUNDED_UNIQUE_PTR` and
   `_LIBCPP_ABI_OPTIMIZED_FUNCTION`, each of which changes a size while `_LIBCPP_ABI_VERSION` stays 1. *Stated limits:* a
   name tested by its spelling passes when the build defines it as itself or undefines it before the line; the line names
   the major version only. Under another library the version macro is no name and the file does not compile; under
   another version or with a switch the assertion fails (so does a library configured with the old ABI as its default:
   stated); before any library header it does not compile. In cerastes those are the front end's own errors. **Exempt
   from `config_macro_read` is exactly an invocation of one of the two macros** whose name stands in a verified file's
   text outside every other macro's invocation and replacement list and outside a directive, with one argument that is a
   decimal literal. Every other read of the two names (without arguments, in `#if`, `#ifdef`, in a replacement list, as
   another macro's argument, stringized, pasted) stays refused; so does `#define static_assert(c, m) int v = (c)` before
   the line. Opt-in (2103).
7. **The refusal of a library class's size ends** (0020, amendment of 2026-12-26, item 6). A size, an alignment, a
   type's width, an enumerator or a macro that comes from the library is the value *of the library that the success line
   names*. What supports it:
   - *values:* over libstdc++ 14, 15 and 16 the front end gives the compilers' verdict on all 948 probed values, over
     libc++ 21 on all but 34. This is kept as a check in `check.sh` over every row of the table
     (`scripts/stdlib_values.py`: the compilers print the values; the front end, clang and g++ read them as assertions).
     **A differing value is red.** The script may list one as known only when its expression is a library call that the
     front end folds, by its text and the bug's number; a size, an alignment, a type or an enumerator has no such list; a
     listed one that agrees again is red. The nine ways tried to bring such a value into verified code, all refused by
     0084, are must-fail tests tied to libc++;
   - *macros* (question 2032): `LC_ALL` and its kin are what the build's own headers define, because they are the same
     headers. Measured by session 1's Step 0 for every top-level standard header alone, over libstdc++ 16, 15 and 14 and
     libc++ 21: over one library the front end's public macros differ from clang's by `linux`, `unix` and
     `__cpp_lib_modules` only (`offsetof`: item 4 (c)); g++ alone has two more `__cpp_lib_*` names, on libstdc++ 14 fifteen
     `f128` names of `<math.h>`, and other texts from its own `<limits.h>`, `<float.h>` and `<stdarg.h>`. "The same
     headers" is no proof, because they branch on what the reader predefines: item 8 keeps the measurement as a check.

   2032 closes with part W's switch and item 8's check; 1615 and 1617 with part S; **for the library that the line names
   and for no other.** 0084's one excuse by position (a library class's size that a system header writes in its own text)
   needs no excuse any more: the value is the build's.
   **Only record 0020's item 6 ends, and with it 0084 C4's "a library class's size" in a bound's operand.** These stand:
   0084 C6 (`noexcept` of a library call), whose reader keeps `library_class_in` (only `reject_library_size` and its calls
   go); C4's condition on a call; C1's refusal of an enumerator of an enumeration that no verified file declares (2033);
   record 0018 item 2. Part S waits for all of keep-written's half B (2125).
   **Stated, not closed:**
   - *a build with another library or version than the line names:* on this row's own workstation plain `g++` reads
     libstdc++ 15 and clang selects 16; no probed value differs between them, but 738 public macros stand after some
     header with 15 only and 257 with 16 only (`errno`, `EINTR`, `INT_MAX`, `PATH_MAX` behind `<atomic>`, `<memory>` or
     `<thread>` among them). Between 14 and 16 four probed values differ. `--stdlib=`,
     `--compiler=` and item 6's line are what a user has against it;
   - a build that defines one of the library's ABI switches is another program (2122: cerastes takes no `-D` of a
     reserved name; only item 6's line stops such a build);
   - a value that the front end folds otherwise than the compilers over one library. **There is no complete list of
     them.** Known at the pin `27b2162025`: `__builtin_wmemcmp`, `__builtin_wcscmp` and `__builtin_wcsncmp` compare
     `wchar_t` as unsigned (EDG bug 0043). **libc++ reaches it in constant
     expressions, libstdc++ does not:** `std::wstring_view(L"a") < std::wstring_view(L"\xffffffff")` is true for the front
     end and false for clang over libc++ 21 (34 of 948 probed rows, all of this kind); every way tried to bring such a
     value into verified code is refused by record 0084;
   - what a compiler's own headers declare: cerastes reads clang's `<stddef.h>` over libstdc++ too, and g++'s declares
     `::nullptr_t` at global scope, clang's does not (a program with a `nullptr_t` of its own behind a using-directive has
     another type in a g++ build; Audit P, F7);
   - a macro that a compiler's features decide (group F's compiler part: `__cpp_lib_modules`,
     `__cpp_lib_is_layout_compatible`, `__cpp_lib_is_pointer_interconvertible` today; M8).
8. **Texts that become false are corrected with the switch:** `config_macros.cpp`'s "cerastes reads libc++, and a build
   may read libstdc++" (group C: the macro names the C++ library, and the program would read another under another
   library), group H's sentence on libstdc++, 0011 item 4's "the SDK, libc++", and 0030, 0031 item 3, 0053 item 1, 0001.
   Group H is measured again per library before its text changes, *with the names that arrive through other headers* (its
   first comparison missed them: 2032); **a name that would change group or outcome is a stop.** *(2135)* **The
   measurement is kept as a check in `check.sh`, from session 2 on:** after each standard header, over every row, the
   public macros and the `__cpp_*` names of the front end, clang and g++; a name that differs and is neither on 0011's
   closed list nor listed in the script with its reason is red. 2032 is not logged closed before this check exists. The library's identity
   macros stay refused in a verified file (group C, 2112) outside item 6.
9. **The tests.** On Linux everything runs on libstdc++ from session 2 on; the C++ tests whose own text has an `#include
   <name>` without `.h` run a second time on libc++ (`run_tests.py --stdlib=libc++`: a second pass, not a mode; 2104,
   2114). A test of one library's own macros or values is tied to it by `// verify-options: --stdlib=...`; it is skipped
   by name on a host without that library, and the second pass never runs it. A golden that names the library is kept per
   library (`<test>.libc++.golden`, `<test>.libstdc++.golden`; 2113).

10. **The names of `<cerastes.h>` and of vlibc's guards** *(2127; unsound and older, found by Step 0)*. The shim has to
   include `<cerastes.h>` for its contracts, so behind a bare `<stdlib.h>` the macros `CERASTES_H`, `CERASTES_ENSURES`,
   `cerastes_old`, `VLIBC_STDLIB_H` and their kin exist for cerastes, and in the build only if the program includes the
   header itself. **A verified file of the program whose own text *reads* such a name is refused, where "reads" is record
   0011 item 4's:** the name as an identifier anywhere but as the macro name of a `#define` or `#undef`, with its routes
   for a pasted name and an expansion record. (A rule on conditionals alone would miss `__VA_OPT__`, a name made a string,
   and a program's own function called `CERASTES_CHECK`.)
   *Not refused:* a read after an `#include` line, in a verified file of the program and processed by the front end, by
   which the build reads the defining file too: for a name of `<cerastes.h>`, a line naming `<cerastes.h>` or a
   `<vlibc/...>` header but `<vlibc/cstdlib>`; for a guard of vlibc, a line naming that header as `<vlibc/...>`. A bare
   `<stdlib.h>`, `<string.h>` or `<cstdlib>` is no such line, and neither is `<vlibc/cstdlib>`: in a build with only
   `-I <vlibc>/include` its `#include <stdlib.h>` finds the platform's header (Audit P, F4). The line counts whether or not the front end read the file again
   (`#include <stdlib.h>` and then `#include <cerastes.h>` is nearly every test, and the second leaves no file record).
   `__CERASTES__` stays the name to test. Built in session 2, with item 8's edit of the same file; a flip of a test is a
   question to the owner. 0011 item 4's "Not on the list, on purpose" is amended for these names.

## Not built, with homes

A sysroot or a cross compiler behind `--compiler=` (refused; M8). MSVC's library (M8). A required check line (the owner
chose opt-in, 2103). More than one libc++. The identity macros accepted outside item 6 (no consumer). `--compiler=` as
the default. A program verified *as built with* an ABI switch (no consumer; M8).

## Tests

Each part's list is in the plan's §1 and §3. Each rule has a must-verify and a must-fail test (invariant 2); a refusal of
the command line is a row of the driver's self-test. Beside the plan's lists, for what it could not know:
- item 4 (part P): `offsetof` and `unreachable` behind each bare header, with a later `<stddef.h>` that gives them; each
  guard of vlibc defined by the program, `VLIBC_CSTDLIB` among them; the pass-through macro defined by the program;
- items 5 and 8 (part W): `LC_ALL` behind `<string>`, in `#ifdef` and as a string's length, per library (2032); a file of
  another row read by its path; `-I` of a library directory;
- item 10 (part W): `#include <stdlib.h>` and then `#include <cerastes.h>`, first of all, verifies; each way of reading a
  name without that line is refused.

## Consequences

- **M5 may verify a program over library classes from session 3's commit on.**
- The result of a run depends on what is installed: the same command can name libstdc++ 16 on one machine and 14 on
  another. The success line says which; a test that needs a version says so by its tie.
- A library upgrade changes the table: bootstrap again. The version check of item 5 catches a table that is out of date.
