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
  **Session 2's text** (2026-12-28, filed before its code; the advisor's read, Fable: `internal/pending/cxx-library/s2/advisor-report-1.md`):
  items 5 and 8 "as session 2 builds it", item 10 rewritten (2127 and 2145 in one rule on the program's text), item 11 new (0011's
  amendment of the same day: 2137, 2142, 2149). The advisor's six blocking changes are taken, five as written; its sentence on the
  operator `noexcept` over a function that the compilers know is replaced by the reason why no such program verifies.
- **Parts and sessions:** T (items 1, 2: the table and `--stdlib=`) and P (item 4: vlibc's forwarder) in session 1; W
  (the default of item 2, items 5 and 8) in session 2; S (item 7) in session 3; C (item 3) and B (item 6) in session
  4. **Until a part's commit, the older records are what cerastes does.** In particular Linux reads libc++ by default
  until session 2, and record 0020's refusal of a library class's size stands until session 3.
  **Built whole** (2026-12-30): T and P, W, S, C (`86e5dd1317`), B (`eda9284d4d`). Session 4's text, filed before its code: item 3's paragraph on what the answer shows (2163) and
  item 6 from "As session 4 builds it" (2164). Left of the row: session 5, which this record does not hold (2040, 2154).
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
   *(2163, Audit C)* **What the answer itself shows is read.** (a) *A switch of the library:* the answer's macros are those of the
   compiler with its own configuration (a clang configuration file, a wrapper, `CCC_OVERRIDE_OPTIONS`), so a switch that it sets is
   there: an answer that defines a name of item 6's closed list which is undefined by default, or gives a name of that list
   that the library always defines another value than its default, is refused. The driver holds the list once, and from
   part B on a self-test compares it with the one of `<cerastes.h>`. Not in the list, because every ordinary answer holds them: `_GLIBCXX_ASSERTIONS`
   (the question has no `-O`) and libc++'s hardening mode. (b) *A framework directory* holds headers that
   a program or the library includes by a plain name (`<tbb/tbb.h>` is looked for in `tbb.framework/Headers`, and libstdc++ 16's
   `c++config.h` asks for it), so on Linux an answer that lists one is refused, wherever it stands. On macOS, whose compiler always lists
   its own last, one is left out of the comparison only behind the last C directory, and only where the line with those words is an
   absolute path that names nothing (a plain directory can have such a name); any other is refused. (c) An entry of the
   answer, or a C directory of cerastes, that does not exist is refused, never compared. (d) A version macro that is
   defined twice is refused. The program runs in cerastes's environment but for the language of its messages.
   *Stated:* the answer shows a switch as it stands behind `<version>`: a configuration that sets one, includes a header and takes it
   back, or that sets it only under `-O`, is not seen. Any other macro or option of the configuration is not compared; the list of
   switches is completed by 2136's measurement. A GCC that has an `include-fixed` directory lists it among its C directories and is
   refused. The option has not been run on macOS; there, by reading, a framework directory that a configuration adds behind the last C
   directory is left out with the compiler's own, and a header in it goes unseen.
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
   *As session 2 builds it:* "read" is the front end's own file record, opened from anywhere, the primary file and its headers or
   another system header; paths are compared canonically, component by component, with the rows' **own** directories (libstdc++ 15's lie
   under `/usr/include`, a system directory of every row, so "a system file" is no test: Audit T1, F3). Two values of the option can
   name one installation (`libstdc++` and `libstdc++-16`): rows with the same directories are one row here. The refusal's tag is
   `other_cxx_library_read`. A unit that read a file of the library and in which no such file defined the version macro (a header that
   includes none of the library's configuration) prints the row's version unchecked. **Before the front end runs in C++, every directory of the chosen row must exist and its first must
   hold `cstddef`** (Audit W1, finding 2): else the run is a tool failure, exit status 3, that says which directory is missing and to run
   `scripts/bootstrap.sh`. (The front end passes a missing directory by, and glibc's `<stdlib.h>` was then read without libstdc++'s
   wrapper: another overload of `abs`, and no library named.) `scripts/stdlib_macros.py` shows that every standard header of every row
   defines the macro, so only a unit that names an internal header alone is unchecked. *Stated:* a GCC installation without a row
   (item 1) has no directories in the table, so a file of it that a program names by its path is read as a system file, by cerastes and
   by the build alike, and the line then names the chosen library only.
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
   name tested by its spelling passes when the build defines it as itself or undefines it before the line, and any tested name when the
   build defines it as a name that the program declares (`-D_GLIBCXX_USE_CXX11_ABI=abi` beside `constexpr int abi = 1;`); the line names
   the major version only. Under another library the version macro is no name and the file does not compile; under
   another version or with a switch the assertion fails (so does a library configured with the old ABI as its default:
   stated); before any library header it does not compile. In cerastes those are the front end's own errors. **Exempt
   from `config_macro_read` is exactly an invocation of one of the two macros** whose name stands in a verified file's
   text outside every other macro's invocation and replacement list and outside a directive, with one argument that is a
   decimal literal. Every other read of the two names (without arguments, in `#if`, `#ifdef`, in a replacement list, as
   another macro's argument, stringized, pasted) stays refused; so does `#define static_assert(c, m) int v = (c)` before
   the line. Opt-in (2103).
   *As session 4 builds it:* the spelling that is tested is that of `name()`, so that a build that defines the name as a function-like
   macro (`-D'_GLIBCXX_DEBUG()'` turns debug mode on) is seen; the comparison is `::__builtin_strcmp`, from the global scope, so that a
   function of that name in a namespace around the line is not called in its place. "Outside every other macro's invocation" includes
   the macros below it: an expansion in which a macro of the program takes part is not exempt. A line in a group that the preprocessor
   skips is refused (nothing is expanded there, so nothing shows what stands around it); a program for two
   platforms puts the other platform's line into a header that it includes from that group. *(Audit B)* Not exempt either, because the line could then pass in a build that it is there to stop:
   (i) a line in a group of which a condition names `__CERASTES__`, or in a file that is included from such a group, at any depth (a compiler
   of the build may not read it); (ii) every such line of a program whose verified files hold, in a skipped group too, a `#define`, an
   `#undef`, or a `#pragma push_macro` or `pop_macro`, of a name that the line's expansion reads: a name that it tests, `static_assert`,
   `__builtin_strcmp`, the check's macro and its helpers. A `#define` with the value that the name has already changes nothing for cerastes and
   no other rule refuses it, but it hides the build's own value. A header without a guard that is included twice, once from such a group, is
   refused for both: a place in the text does not tell the two apart. *The list, measured (2136):* 1,794 names that the headers of libstdc++ 16 and 15 and libc++ 21 test, each set on
   the command line; where the preprocessed text of a header changed, against the 13,000 values of item 7, 47 mangled names and the
   layouts that g++ and clang print. On it is what the library offers a build as a switch of its ABI, whether or not a measured value
   moves: beside the names above `_GLIBCXX_USE_POSIX_SEMAPHORE` (libstdc++ 15: `std::binary_semaphore` of 32 bytes for 4; its header
   says that it alters the ABI), and of libc++ every `_LIBCPP_ABI_*` that changes a header's text when a build sets it, and
   `_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR`: 5 names and 28, one of them read in the header and not measured
   (`_LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT`: on macOS alone `std::random_device` has 1 byte for 4 with it). On
   FreeBSD libc++ sets the `_LIBCPP_DEPRECATED_` name itself, so the line refuses every build there. *Left out:* `_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT`, which
   libc++ sets itself on Apple's 64-bit Arm, so that the line and `--compiler=` would refuse every ordinary build there (no size
   changes with it, `std::string().max_size()` does, which no accepted program can read today: `internal/notes/m5.md`); names that are no switch (what the library computes from the platform and defines
   for itself, `_GLIBCXX_NOTHROW` and its kin); `_LIBCPP_HARDENING_MODE`, `_GLIBCXX_ASSERTIONS` and the options that add or remove
   declarations (`_LIBCPP_REMOVE_TRANSITIVE_INCLUDES`, `_LIBCPP_ENABLE_*`), with which no measured size or value changed: a class or a name is
   there or not, and `std::hash`'s empty base has another name. *No line sees* a compiler's option
   that has no macro (`-fpack-struct`, `-fshort-enums`: they change sizes). The names of libc++ on macOS, 20 and 22 are not measured.
   The driver's list for `--compiler=` (item 3, 2163) and this one are compared by the driver's self-test. *Stated:* a clang
   build of a program that brings an own `__builtin_strcmp`, a reserved name, into the global scope by a using-declaration or an inline
   namespace runs that function. A line that a build leaves out for another reason (a macro of the program's that is set for cerastes
   alone) checks nothing there. Neither does cerastes judge what it does not read: an `#undef` in a header that is included under `#ifndef __CERASTES__`
   disarms the line in the build, and the number in the header of the other platform is checked where that header is read. In a template that nothing instantiates no compiler evaluates the line: cerastes refuses templates
   today, and the session that accepts them must not exempt a line inside one (`internal/notes/m5.md`).
7. **The refusal of a library class's size ends** (0020, amendment of 2026-12-26, item 6). A size, an alignment, a
   type's width, an enumerator or a macro that comes from the library is the value *of the library that the success line
   names*. What supports it:
   - *values:* over libstdc++ 14, 15 and 16 the front end gives the compilers' verdict on all 948 probed values, over
     libc++ 21 on all but 34. This is kept as a check in `check.sh` over every row of the table
     (`scripts/stdlib_values.py`: the compilers print the values; the front end, clang and g++ read them as assertions).
     **A differing value is red.** The script may list one as known only when its expression is a library call that the
     front end folds, by its text and the bug's number; a size, an alignment, a type or an enumerator has no such list; a
     listed one that agrees again is red. The nine ways tried to bring such a value into verified code, all refused by
     0084, are must-fail tests tied to libc++. *(Audit W1, finding 4: a tenth way verifies, older and not the library's alone:
     `decltype(std::conditional_t<(COND), int, long>{})`, where COND is a value that the library computes, picks an overload by
     its type: `internal/pending/cxx-library/s2/audit-w1/` `sl3b`, `wv`, `sz`. Of `T{}` with an empty list the front end keeps no name.
     Half B closes it in record 0084 C7 (v), in a commit of the same day; open in a tree without that commit);*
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
     end and false for clang over libc++ 21 (34 of 948 probed rows, all of this kind); nine of the ten ways
     tried to bring such a value into verified code are refused by record 0084, and one is open (above);
   - what glibc declares for GCC alone: the overloads of `wcschr` and four more (refused by name), of `index` and `rindex` (0011,
     session 2's amendment, (5));
   - what a compiler's own headers declare: cerastes reads clang's `<stddef.h>` over libstdc++ too, and g++'s declares
     `::nullptr_t` at global scope, clang's does not (a program with a `nullptr_t` of its own behind a using-directive has
     another type in a g++ build; Audit P, F7);
   - a macro that a compiler's features decide (group F's compiler part: `__cpp_lib_modules`,
     `__cpp_lib_is_layout_compatible`, `__cpp_lib_is_pointer_interconvertible` today; M8).
   *(Completed before its code, session 3, 2026-12-29; read by the advisor, whose corrections are in it.)*
   (a) **What is accepted from now on:** `sizeof` and `alignof` whose operand is a *type*: a class of the C++ library by (c), or a reference to one, by its name or through an alias (not a `decltype(e)` that the program wrote, whose type the library's overloads pick; one in the library's own text is not refused by this item, though 0084 C7 still refuses the operand where it reads it: `std::ranges::iterator_t<std::string>`), in code, in an annotation, in an array's bound, as a
   `case` label, an enumerator's value (of an enumeration without a fixed type) or a `constexpr` variable's initializer. A template argument list that the program writes in it, or in an alias of its own on the way, is judged as written by record 0084 C9: without that clause
   `sizeof(std::pair<short, std::conditional_t<noexcept(abs(k)), int, char>>)` verified as 4 and is 8 for both compilers. The value is the front end's over the chosen row, for a build in `-std=c++20` with the target's default options (0011 item 4).
   (b) **What stays refused, each by its own rule:** an operand whose *expression* has a library class as its type, a cast, `T(e)` and `T{e}` to one among them (0084 C7: `sizeof(*p)`, `sizeof(std::string("a"))`); an object, a parameter or a
   member of a library class (M7), so also `sizeof` of a program's class that holds one; an array of them (0063 item 14); a template instance with a non-type template argument, a default one too (`std::array<int, 3>`, `std::span<int>`: 0024 item 6);
   a call under `sizeof` (0020 item 5) and in a bound (0084 C4); in a bound, a `sizeof` of one nested in an expression operand (C4's reader; refused although right); `noexcept` of a library call (0084 C6); an enumerator that no verified
   file declares (0084 C1, 2033). **`reject_library_size` stays for four operands:** a class that (f) names, the program's own `decltype(e)` or `typeof` over a library class (`alignof` of one through a reference: the front end drops the word, so there every `alignof` of the class is refused in a program that has such a `decltype`), and two that no row of the check stands behind: `__datasizeof` of a library class (g++ has no such operator), and `sizeof` or `alignof` of a class of another system
   file, or of the program, that holds one as a member or a base (the second leans on M7's refusal otherwise, and would open in silence with M7).
   (c) **Whose a class is.** `library_class_in` stays, for 0084's C4, C6 and C7, and goes by the file as well as by the namespace: a class is the library's when it is declared in `std` or inside it, **or in a file under the chosen row's own
   directories** (`of_cxx_library`, item 5's list). By the namespace alone `std::vector<int>::iterator` was the library's over libc++ (`std::__1::__wrap_iter`) and not over libstdc++ (`__gnu_cxx::__normal_iterator`). The position asked is the class's
   definition, or, where it has none, its first declaration; of an instance, that of its template or partial specialization, never the place that made it; a declaration that the program adds does not move it. This refuses more, never less.
   (d) **The check** (`scripts/stdlib_values.py`, in `check.sh`'s static stage, over every row of the table that has a compiler of its library on the machine). Its rows are a list kept in the repository: `sizeof`, `alignof`, a value, a type equality
   (`std::is_same`), an enumeration's size and its enumerators' values. The list holds session 1's 948 rows and, for every name that the library's own module export list gives (libstdc++'s `bits/std.cc`, libc++'s `std/*.inc`), what can be
   asked of it: of a class that is no template its size and alignment, of a template the same over one or two ordinary argument lists and over a structure of alignment 1, 4, 8 and 16, of an alias of a scalar type which fundamental type it is,
   of an enumeration its size, signedness and enumerators; and every library class whose definition has `alignas`, an `aligned`, `packed` or `mode` attribute, `[[no_unique_address]]` or a bit-field. A class that the front end alone lays out wrongly ((f)) is no row: only its must-fail test holds it, so nothing turns red when the front end is mended. Measured on x86-64 Linux alone, for libstdc++ 16 and 15 and libc++ 21: macOS's libc++, libstdc++ 14 and libc++ 20 and 22 (CI's other profiles) have not been read. The compilers print the values in
   `-std=c++20`, each with `-O0` and `-O2`; g++, clang and the front end (by the driver's own command line for the row) then read every printed line as a static assertion. *Which pairs are vouched:* libstdc++ *N* by g++-*N* and by clang, libc++ by clang
   alone (a g++ build over libc++: stated); a row that one compiler alone compiles is listed with it. **Red:** a row that g++ and clang print differently over one library (no value of the front end's can then be right for both); a row on which the
   front end's verdict differs from a compiler's; a row that no longer compiles where it did. A row may be listed as known only as this item says above (a library *call* that the front end folds, by its text and its bug's
   number); a row over which g++ and clang differ only with a must-fail test in which cerastes refuses it.
   (e) **What supports a name that is not on the list:** nothing but that the front end reads the library's headers as the compilers do: the macros it predefines, the builtins and traits it answers, the constants it folds in the library's own text, the
   specialization and overload it picks there, and the ABI's layout. So also for a template over a type of the program beyond (d)'s structures, and for the library after a `#define` of one of its switches in the program's text (session 4, 2136). The
   check is a sample, wide but not complete.
   (f) **A library class whose layout leans on reused tail padding in an uncertain way is refused** (Audit S, Fable, its re-read, and the wide sweep that followed; each program below verified in a build of this session and has another size in a compiler's, and `main` refused it). Four things were shown. *One:* whether what follows a base or a `[[no_unique_address]]` member may
   stand in its tail padding depends on whether its class is a "POD for the purpose of layout", and g++ and clang do not agree on that word (`sizeof(std::ranges::in_found_result<std::ranges::in_found_result<int*>>)` is 16 for g++ and 24 for clang over one libstdc++). *Two:* the front end itself is wrong where such a member's
   class ends in a bit-field (`in_out_result<char, std::formatter<int>>`: 20 for it, 16 for all three compilers). *Three:* a library class can take the size of a type that does not stand in it (`std::list`'s node holds `unsigned char[sizeof(T)]`).
   *Four:* two subobjects of one empty type must have two addresses, and the front end does not look into a union for this: `std::optional<std::optional<char>>` over libc++ is 3 for it and 4 for clang++ (`struct S {}; struct In : S { char x; }; struct St { union { In v; char n; }; bool b; }; struct P : St, S {};`: 2, and 3 for all compilers).
   So every class is asked that `sizeof` or `alignof` of a library class can lean on: **the class itself, its bases, its members' classes and arrays' elements, the type arguments of every instance on the way, behind pointers and references too, and the classes around it,** at any depth; one that is not complete is passed by
   where it is reached by an argument alone, because no size of it was taken. For each such class: **a `[[no_unique_address]]` member's class is empty or has no tail padding, and the front end gives it no more than its size; a base is empty, or has no tail padding, or is certainly a POD for layout or certainly none, and the front end's own size of it as a base is the one that this reading gives** (it takes some classes for a POD that are none)**; and the empty parts of the class stand where all compilers put them.**
   Refused too (re-read RS2): a virtual base in which a `[[no_unique_address]]` member stands at any depth (24 for the front end, 16 for all compilers), and a `[[no_unique_address]]` member declared behind a bit-field of its class (g++ 4, clang++ 8; one inside an anonymous union or structure does not count, there all readers agree).
   *The empty parts* are the empty classes among its bases, members and arrays' elements, at any depth and through unions, one with an `alignas` too. Refused is a class in which two of one type that are not alternatives of one union stand at one place; one of which a part ends past the class; one with a base of which a part stands behind the end of its data;
   and one with two parts of one type anywhere, an empty base or `[[no_unique_address]]` member that the ABI moved off offset 0, and a bit-field (over libstdc++ an explicit alignment too, which g++ and clang++ treat differently there). *Empty:* every data member a `[[no_unique_address]]` one and empty
   itself, every base empty, no virtual function or base, size 1. *No tail padding:* the end of its data (a bit-field: its last bit) is its size, a base or `[[no_unique_address]]` member in it taken with the smallest data size that a reading gives. *Certainly none:* a base class, a virtual function, a constructor that is user-provided, a destructor
   that is user-provided, the only one that the class declares and has no `requires`, a non-public data member with a name, or an ordinary member whose class is certainly none. *Certainly one:* an aggregate without any of these, without a declared special member, a default member initializer, a reference member, an unnamed bit-field that is not public, an explicit alignment, or a
   `[[no_unique_address]]` member at any depth, whose members' classes are certainly ones; a lambda's type is neither. Everything else is refused, `unsupported_expression`, "a class of the library whose layout GCC, Clang and the front end may compute differently". No tail padding of a `[[no_unique_address]]` member is ever leaned on.
   The rule asks the class, not a list, so one that no row names is judged too, and it is asked in C++ of a class of any file that is not verified, a third-party header's or the system's, whose layout the front end computes with the same faults; no test had one that falls.
   *Measured:* every exported class of the libraries in 40 wrappers and nested in them: 486 types over libstdc++ 16, 476 over 15 and 248 over libc++ 21 on which some reader differs, and all are refused; of the generators' random classes (the builder's, and the auditor's with 61,452) none that is accepted differs once the refusals of RS2 are in, as long as no attribute stands in them; the auditor's dump of every nameable class of a wide program (3,260 over libstdc++ 16, 4,430 over libc++) has one that differs, and it is refused. The everyday classes (strings, containers, `pair`, `tuple`, `optional`, `variant`, `function`, smart pointers, `chrono`) are accepted.
   *The price:* over libc++ `std::optional` around another `optional`, a `variant`, or a pair or tuple that holds an `optional`, though most of these sizes agree because padding hides the fault; over libstdc++ a `tuple` of two empty classes (`std::tuple<std::less<int>, std::greater<int>>`). So too, though its own size is certain, a class that only names such a type (`std::vector<R>`, `std::unique_ptr<R>`), where the program makes R complete elsewhere; alone it is accepted, since nothing took R's size. Mending the front end (a fork session: a member whose class ends in a bit-field, an empty base behind a union) ends most of it; g++ against clang++ stays. **M7 owes the same rule** to a program's own classes and to objects of the library's; for a program's own class it is simpler and safer to refuse virtual bases, `[[no_unique_address]]` members of class type, packed classes, a bit-field wider than its type and a base that holds only an array of length 0 at the declaration (of 10,494 random classes with attributes 61 were accepted here and differ), and to leave this walk to the library's.
8. **Texts that become false are corrected with the switch:** `config_macros.cpp`'s "cerastes reads libc++, and a build
   may read libstdc++" (group C: the macro names the C++ library, and the program would read another under another
   library), group H's sentence on libstdc++, 0011 item 4's "the SDK, libc++", and 0030, 0031 item 3, 0053 item 1, 0001.
   Group H is measured again per library before its text changes, *with the names that arrive through other headers* (its
   first comparison missed them: 2032); **a name that would change group or outcome is a stop.** *(2135)* **The
   measurement is kept as a check in `check.sh`, from session 2 on:** after each standard header, over every row, the
   public macros and the `__cpp_*` names of the front end, clang and g++; a name that differs and is neither on 0011's
   closed list nor listed in the script with its reason is red. 2032 is not logged closed before this check exists. *As session 2
   builds it:* `scripts/stdlib_macros.py`, with its self-test; an entry of its list names the row, the header or headers, the name, the
   side that has it and a reason, and an entry that no longer occurs is red too. Group H's sentence becomes true for both libraries
   ("the headers of another compiler, or of another C++ library, define it differently from the ones cerastes reads"). The library's identity
   macros stay refused in a verified file (group C, 2112) outside item 6.
9. **The tests.** On Linux everything runs on libstdc++ from session 2 on; the C++ tests whose own text has an `#include
   <name>` without `.h` run a second time on libc++ (`run_tests.py --stdlib=libc++`: a second pass, not a mode; 2104,
   2114). A test of one library's own macros or values is tied to it by `// verify-options: --stdlib=...`; it is skipped
   by name on a host without that library, and the second pass never runs it. A golden that names the library is kept per
   library (`<test>.libc++.golden`, `<test>.libstdc++.golden`; 2113).

10. **The names of `<cerastes.h>` and of vlibc's headers behind a bare `<stdlib.h>`** *(2127 and 2145; both unsound and older;
   rewritten at session 2)*. The shim has to include `<cerastes.h>` for its contracts and declares vlibc's own functions, so
   behind a bare `<stdlib.h>`, `<string.h>` or `<cstdlib>` names exist for cerastes that the build has only if the program includes
   the header itself: the macros `CERASTES_H`, `CERASTES_ENSURES`, `cerastes_old`, `VLIBC_STDLIB_H` and their kin, and the functions
   `cerastes_owns`, `vlibc_abs` and their kin (`#ifdef CERASTES_H` took the arm that no build takes; an `int vlibc_abs(long)` of the
   program lost the call `vlibc_abs(1)` to vlibc's `vlibc_abs(int)`).
   **The names** are no list of ours: every macro of which the front end placed a definition in the **defining file** F, and every
   entity of the **global** namespace (a function, a variable, a type, a template, an enumerator of an unscoped enumeration) of which
   it placed a declaration there, the first or a later one; F is `<cerastes.h>` or a file of vlibc's shim directory. A name that the
   platform's own headers declare or define too (`malloc`, `labs`) is none of them. The members of the namespace `cerastes` are no names
   of this rule (see the namespace below). F declares no operator function, no literal operator and no conversion at namespace scope,
   which a program reaches without writing a name; a unit in which it does is an internal error.
   **Rule.** *A file of the program whose own text reads such a name is refused (`verifier_header_name`, at the token) unless the
   build reads F before that place.* "Reads" is 0011 item 4's, **and here a write is a read too**: the name as an identifier anywhere,
   the macro name of a `#define` or `#undef` included, in a skipped group too, with its routes for a formed name, an expansion record and
   a command-line body (which has no place: it is refused unless the program has, anywhere in the unit, a line by which the build reads F). Between the front end's reading of F and the
   program's own include, `#undef CERASTES_ENSURES` takes from cerastes what the build's include then defines, and `#define CERASTES_H`
   makes the build's include empty. **So is a name in a `#pragma push_macro("N")` or `pop_macro("N")`** *(as built)*: a `pop_macro` after the
   program's include undid it here and not in the build, and the wrong arm verified.
   **"The build reads F before that place"** means: an `#include` line that names F, in a file of the program, that the front end
   processed (did not skip), stands before the token in the order of translation. A line that names F is, by its `<...>` form,
   `<cerastes.h>` for `<cerastes.h>`; `<vlibc/stdlib.h>` or `<vlibc/string.h>` for that header and for `<cerastes.h>`, which each of
   them includes; `<vlibc/cstdlib>` for its own guard alone (in a build its `#include <stdlib.h>` finds the platform's header: Audit P,
   F4). The same names between quotes (`"cerastes.h"`, `"vlibc/stdlib.h"`, `"vlibc/string.h"`, `"vlibc/cstdlib"`) count only where the
   front end's file record says that this line opened F. No other spelling counts, whatever it opened: a header name that comes from a
   macro, a path, and `"stdlib.h"`, `"string.h"` or `"cstdlib"`, which open the shim here and the platform's header in the build. A bare
   `<stdlib.h>`, `<string.h>` or `<cstdlib>` is no such line in either form, though it opened F here. A `<vlibc/...>` line counts for
   `<cerastes.h>` only in a unit where the definition of that header's own guard (`VLIBC_STDLIB_H`, `VLIBC_STRING_H`) is the header's,
   placed there by the front end; where the program or the command line defined the guard, the body is skipped in the build too and the
   line brings nothing.
   *The line counts whether or not the front end opened F again* (`#include <stdlib.h>` and then `#include <cerastes.h>` is nearly
   every test, and the second leaves no file record). *That it was processed is shown, never assumed.* The definition is the front end's
   own listing (`pragma_gate.h`), which marks each line live or skipped: live in the listings of both readings. Three shortcuts save that
   run, and each may only say "processed" where the listing would (a self-test compares them with it, by the hook `include_evidence`; *as
   built* only the second is used, the listing decides the rest): a file record of the line; the
   line's place outside every conditional group of a file that was opened; a macro definition of which the front end holds its own record,
   matched by its sequence number, where the innermost conditional group of the `#define` line and of the `#include` line is the same
   arm. A line for which none of these speaks does not count. **The evidence is of one reading of the line, and the line counts from that
   reading's own place in the order of translation** (the record's, the definition's, the listing's), never from an earlier opening of the
   same file; "before that place" is before the first time the front end read the token's line. **A program header's include guard is not
   taken for live by its shape:** a program can define the guard's name first. A counting line under `#ifdef __CERASTES__` is the
   program's own doing (0008): such a program says that the two builds differ.
   **The namespace `cerastes`:** its name stands in every written-out annotation (`[[cerastes::requires(...)]]`), so the token is not
   read as such a name. Refused instead, unless the build reads `<cerastes.h>` before it: a namespace definition of `cerastes` in a file
   of the program, whatever it holds (an empty one, `inline`, `namespace cerastes::x`), an alias or a using-directive that names it, a
   using-declaration of a member, and a declaration by a qualified name. Without one of these the build has no namespace of that name: a
   qualified name in code is an error there and no argument's type brings the namespace into a lookup, so a member's name needs no rule.
   *As built, one test for all of these:* the token `cerastes` outside `[[ ]]`, anywhere in the text of a file of the program (a local
   variable of that name is refused too, fail closed).
   *Reported* after the configuration macros (0011 item 4), and only when nothing else was: a program that is refused for another
   reason keeps that error alone. `__CERASTES__` stays the name to test. vlibc's headers and vlibc's own sources are no files of the
   program for this rule.
   *Refused though right (fail closed):* a member or a local of the program's with one of these names, a macro's parameter of that name,
   in a file behind a bare `<stdlib.h>` that never includes the header; a read before the program's own first include, also where no shim
   header was read; a written-out annotation that names `cerastes_owns` behind a bare header; a name in a replacement list that is
   defined before the include and used after it. 0011 item 4's "Not on the list, on purpose" is amended for these names; 0050 item 8 (a
   C++ function of a `vlibc_` name is an ordinary one) stands where the program includes the header.
   *Looked at, no hole found (the advisor's F1):* a program macro that stands between the front end's reading of F and the program's own
   include and changes the declarations that the build then reads (`#define size_t unsigned char` before `<vlibc/stdlib.h>`): gcc and
   clang refuse each program tried, in C and C++, because every type word of vlibc's own declarations stands in its declaration of a
   standard function too, which then conflicts with the platform's. A change of vlibc's headers that ends this ends the argument.
   *What this closes of question 2130* (a program that defines the platform's own guard before the header): a name counts as the
   platform's only where the platform's headers declare or define it in this unit, so behind `#define _STDLIB_H` the names `labs`,
   `malloc`, `strlen`, `NULL`, `EXIT_FAILURE` are the shim's and refused (question 2152). *Left:* in C such a program has `size_t` for
   cerastes alone; no wrong program was found (the build has no such type and does not compile).
   **The comparison** *(question 2156; the session's second commit; in front of it the rule above stays, which only refuses more)*. The
   rule above lets six kinds of program through, all older than it (Audit W2a's five and counsel's: `internal/pending/cxx-library/s2/audit-w2a/`,
   `counsel-2/`), one of them without any unusual name: `<vlibc/stdlib.h>` included inside a namespace behind a bare `<stdlib.h>`. A list of the ways a
   name can arrive had grown in every read of it, so, as for question 2140, two results are compared: the program as cerastes reads it, and
   as its build does.
   F is `<cerastes.h>` and the files of vlibc's shim directory, by canonical path or by their bytes; a token is F's when its innermost
   file is in F, or when it comes from a `<stddef.h>` that a file of F includes directly (with what that includes). E is the erased
   reading. Where E opened a file of the shim directory, the program is preprocessed once more, erased, with the user's `-I` directories
   first and without the driver's shim directory: B. The program is refused (`verifier_header_name`) unless all of these hold.
   (1) *Program.* E and B without F's tokens are the same token sequence. (2) *Files.* B opens no file that the run did not open (by
   name, canonical path or bytes). (3) *F's text.* For each file of F that B reads, its tokens in B are its tokens in E. (4) *Place.* In
   E and in B, F's tokens stand inside no bracket that a token outside F opened, `extern "C" {` and `extern "C++" {` excepted, and the
   last token outside F before them that is neither a `#` line nor a `_Pragma(...)` is none, `;`, `}` or that `{` (*as built:* the
   preprocessed text keeps both, and libc++'s headers end with a `_Pragma`; neither excuses what stands before it). (5) *Names.* Each
   identifier token outside F in B, annotation groups taken away, whose spelling is a name of F's has a declaration of it before it in
   B, by F or by a system file.
   The names of F's are every identifier in F's tokens in E that begins with `cerastes`, `vlibc_` or `__vlibc_`, and every other name
   that F declares at its outermost level in E with no declaration by a system file before it.
   A system file declares a name where it stands outside all brackets but `extern "C"`'s, not after `::`, `.` or `->`, directly before
   `(` or `;`. At F's outermost level every identifier that is no keyword is a declared name, `(name)` and `(*name)` included; an
   `operator` or `enum` there is an internal error. A B that the front end refuses is a refusal at that place.
   The report stands at the program's own token, else at its `#include` line; it is made last, in a run with no other report.
   **`#line` directives and linemarkers in every reading** (Audit X1; `audit-x1/l2.cpp`): the conditions take a token's file from the
   preprocessed text, and such a directive writes that text; 0011's gate sees only those that the verified reading processes. So each of the
   other readings (E, B, and the one with the user's `-I` first) is run with the front end's raw listing, which has a line for every one that
   was processed, and a program with one in a file of its own is refused, `line_directive_in_verify`. One in a group that no reading takes
   stays accepted. "What the program's build reads" is meant but for what the program guards with `__CERASTES__`, which is defined in E and B:
   such a program says that the two builds differ (0008).
   *How it is built:* on the third reading's machinery (`compare_build` in `src/driver/two_readings.cpp`); B is started when E's output
   names a file of the shim directory, so a program without one costs nothing. Measured, new against old: 0 to 0.2 s, 0.4 s behind
   `<string>`; the listings 7 to 170 ms a reading. A file of F that B reads without a token counts as different in (3); in (5) an attribute group is passed over only when all of
   it is cerastes's. *Refused though right:* one of vlibc's headers or `<cerastes.h>` included inside a namespace or a function, or after an unfinished
   declaration; a macro of the program's over a word of F's text between the two reads. *Flips:* none in 25,957 runs for each library.
   **A flip of an existing test is a question to the owner.**
11. **What part W found that a compiler reads otherwise** *(2142, 2149, the owner's (a); 2137, by the 15-minute rule)*: `#include_next` in
   the program's own files, a function of the platform's declared again with another exception specification, and four feature-test
   macros. The rules are 0011's, amendment of 2026-12-28 (session 2).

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
- item 10 (part W), must fail: `"stdlib.h"` between quotes and through a macro; `#undef CERASTES_ENSURES`, `#define CERASTES_H` and
  `#define VLIBC_STDLIB_H` between the shim and the program's include; the guard defined before `<string.h>`; a header without a guard
  opened twice, its include live the second time only; each way of reading a name; an own `vlibc_abs`; `decltype(vlibc_abs(1))` (in a
  template it is refused earlier, until M5); each form of the namespace. Must verify: `#include <stdlib.h>` and then `#include <cerastes.h>`, first of all; a guarded
  header of the program's that holds the include; the three tests that session 1's draft of 2145 flipped;
- item 11 (0011, session 2's amendment): (1) in each spelling and in a skipped group, a comment and a literal that only look like it
  accepted; (2) both directions, `namespace my { extern "C" ... }`, the same specification accepted; (3) each of the four names.

## Consequences

- **M5 may verify a program over library classes from session 3's commit on.**
- The result of a run depends on what is installed: the same command can name libstdc++ 16 on one machine and 14 on
  another. The success line says which; a test that needs a version says so by its tie.
- A library upgrade changes the table: bootstrap again. Item 5 catches a table that is out of date where the chosen row's directories
  are gone or hold another version. *Stated:* a newer GCC that is installed beside it is not seen until bootstrap runs again: the build
  then reads the newer library, and the line names the older one.
