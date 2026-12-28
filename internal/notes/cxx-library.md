# The C++ library row: notes for its sessions and for the rows after it

Plan: `.claude/plans/cxx-library.md` (questions 2100 to 2124, record 0083). Evidence of the planning:
`internal/pending/cxx-library/planning/` (`README.md` first).

## What the rows after it may rely on, and from when

| From | What holds |
|---|---|
| session 1 (parts T, P) | `cerastes verify --stdlib=libstdc++|libstdc++-<N>|libc++` exists; the default is still libc++ on Linux; vlibc's shim directory has the exact forwarder `cstdlib` and its headers forward before their guard, so `std::malloc` through `<cstdlib>` alone has its contract under both libraries; `scripts/shim_fingerprint.py` checks in `check.sh` that cerastes sees the compilers' global namespace after every include form; `run_tests.py --stdlib=libc++` is the second pass |
| session 2 (part W) | On Linux the default is libstdc++ (the installation clang selects). The success line says "; built with libstdc++ 16" when the unit read the library. A C++ test that includes a C++ library header runs under both libraries; a test of one library's own things carries `// verify-options: --stdlib=...`; a golden that names the library exists per library |
| session 3 (part S) | A size, an alignment, a type's width, an enumerator or a macro that comes from the library is the build's; `sizeof` of a library class is accepted; `scripts/stdlib_values.py` checks the front end against g++ and clang on every row of the table. **M5 may verify over library classes** |
| session 4 (parts C, B) | `--compiler=<program>`; `CERASTES_BUILT_WITH_LIBSTDCXX(<major>)` and `CERASTES_BUILT_WITH_LIBCXX(<major>)`, which also refuse a build with one of the library's ABI switches |

**For M5a:** `std::integral` is `std::__1::integral` under libc++ and `std::integral` under libstdc++ (the ten IL
goldens exist in both forms after session 2): "identified by entity, through inline namespaces" must hold for a name
with none. **For M5.0 (type traits):** a static assertion over a library entity is evaluated on the build's library
from session 2 on; libc++ and libstdc++ disagree on 79 of 598 probed values (`planning/s2/diff-v1-s16.txt`).

## Not built by the row, with homes

- **A sysroot, a cross compiler or another target behind `--compiler=`:** refused (the answer's C directories are not
  cerastes's own). Home: M8, with the other platforms.
- **MSVC's library:** M8, with MSVC.
- **The build's check required in every C++ file that reads the library:** the owner chose opt-in (2103).
- **A build that sets the library's ABI switches** (`-D_GLIBCXX_DEBUG`, `-D_GLIBCXX_USE_CXX11_ABI=0`): another program
  than the verified one; stated (2122). Only the check line stops it. Verifying a program *as built with* such a
  switch (an allowed `-D`, as MA A1 allows `-mbmi2`): no consumer; M8.
- **A header that reaches the C header by `#include_next` without `<cstdlib>`** (libstdc++'s `bits/std_abs.h`, from
  `<cmath>`): no vlibc contract until the program includes `<stdlib.h>` or `<cstdlib>` (fail closed).
- **The compiler's part of the feature-test macros** (group F, question 672): over one libstdc++ the front end defines
  `__cpp_lib_modules` and clang does not; g++ defines `__cpp_lib_is_layout_compatible` and
  `__cpp_lib_is_pointer_interconvertible` and clang does not. A verified file may read them in `#if`. Home: M8
  (`internal/notes/m8.md`). The library's part closes with session 2.
- **A value that the front end folds otherwise than the compilers over one library** (`__builtin_memcmp`: 2 here, 1
  in gcc and clang): the keep-written session's item 4. Over libstdc++ `std::string_view::compare` does not reach that
  builtin in a constant expression, so 1614's program agrees there; over libc++ it does not.
- **More than one libc++; libc++ of another version than the installed clang's:** no consumer.

## Facts worth keeping

- libstdc++'s `<cstdlib>` and `bits/std_abs.h` say `#include_next <stdlib.h>`; libc++'s `<cstdlib>` says `#include
  <stdlib.h>` and its own `stdlib.h` says `#include_next`. A shim that stands first is passed by under libstdc++.
- **The shim cannot stand after the C++ library's directories** (the planning's first design, withdrawn, 2121):
  `<vlibc/stdlib.h>` is then found after the library, its `#include_next` goes straight to glibc, and the library's
  own `stdlib.h` wrapper with `abs(long)` and its kin is never read, while a compiler with `-I <vlibc>/include` reads
  it. And a program that defines vlibc's guard then cuts glibc's header off in C++.
- libstdc++ wraps only `stdlib.h`, `math.h`, `complex.h`, `fenv.h`, `stdatomic.h`, `stdbit.h`, `stdckdint.h` and
  `tgmath.h`; libc++ wraps most C headers. So what a C test read as C++ includes differs by library, and yet its Viper
  is byte-identical (the planning's comparison).
- **A plain forwarder is not exact either** (2123): `#include_next <cstdlib>` then `#include <stdlib.h>` makes cerastes
  read libstdc++'s `stdlib.h` wrapper (`using std::abs;` at global scope) for a program that wrote only `<cstdlib>`;
  the build never reads it. The exact one sets `_GLIBCXX_INCLUDE_NEXT_C_HEADERS` around the include, as libstdc++'s
  own `<cstdlib>` does, and needs the shim's `#include_next` before its guard so that a later `<stdlib.h>` still
  reaches the wrapper.
- **The net for all of this is the fingerprint** (`planning/s3/fp/run.py`): bits for "`abs(1L)` is a `long`",
  "`div(1L, 1L)` is an `ldiv_t`", "`abs(1LL)` is a `long long`" and the guards `_GLIBCXX_STDLIB_H`, `_GLIBCXX_CSTDLIB`,
  `_STDLIB_H`, `_LIBCPP_STDLIB_H`, read from the error on `char (*fp)[F + 1] = 1;` in g++, clang and cerastes.
- `scripts/vlibc_contracts.py` and `check_vlibc_headers.sh` take only `*.h` in the shim directory; part P admits the
  one name `cstdlib` (record 0046 item 3 amended). vlibc's own `CLAUDE.md` says the directory holds only headers named
  after C headers and that every header has one shape with its guard first: both sentences and vlibc's tests change.
- `g++` (15) reads `/usr/include/c++/15`; `g++-16` and `clang++-21` read 16; every program loads `libstdc++.so.6` of 16.
- The scratch method of the planning: one tree, the driver configured again with other
  `-DCERASTES_CXX_SYS_INCLUDES=` (only the driver's files rebuild), a no-prover differential with the
  `silicon_timeout` hook, the prover only on what differs. About 0.7 s a pair for a C test read as C++.

## What session 1 found that the plan does not say (2026-12-28; read this before session 2)

**The start.** Session 1 began from a `main` with half B's Commits 1 and 2 only (question 2125). The rest of half B (2026 and 2030 with one
more EDG change, 2029, Commit 3) comes later: after its pin move repeat the header sweep, the value probe and the fingerprint
(`internal/pending/cxx-library/s1/step0/`, `scripts/shim_fingerprint.py --all`). **Session 3 waits for all of half B.**

**Session 2 (part W), beside the plan's list:**
- *Ties:* the plan's §1 is out of date; the table is `internal/pending/cxx-library/s1/step0/outcome.tsv`. 13 tests more need the tie and
  `reject_library_class_sizeof_wrong.cpp` until session 3 (question 2128, answered (a)); two ties of the plan are not needed.
- *Item 10* (question 2127, widened): every read of a name of `<cerastes.h>` or of a guard of vlibc's in a file that has not included
  the header itself. First must-verify: `#include <stdlib.h>` and then `#include <cerastes.h>` (the second leaves no file record).
- *Question 2137:* `__cpp_modules`, `__cpp_lib_modules` and the two names of g++ alone on 0011's closed list. *Question 2142:*
  `#include_next` in the program's own files refused (his (a)).
- *Question 2145:* a program's own function with one of vlibc's `vlibc_` names; a draft with its diff is in `internal/pending/cxx-library/s1/draft-2145/`; it flips
  three existing tests (his word is needed, with the list). *Question 2149:* a C library function declared again without `noexcept` in C++ is refused (his (a)); the list of the tests that change goes to him
  before any line does.
  *Question 2148* (his (a)) waits for vlibc's next change; *2150* and *2130* go to S10.
- *Owed by session 1:* the no-prover comparison of the whole corpus under libstdc++ on vlibc's final headers (`tools/proof-t1.sh`), before the switch.
- *Item 5* (2134): a file of another row read by its path. libstdc++ 15's files lie under `/usr/include`, so the rule compares with the rows'
  own directories, never with "a system file" (audit T1, F3).
- *Item 8* (2135): the comparison of public macros over one library becomes a check; 2032 is not closed before it stands. The tool that
  measured: `step0/macros/`.
- *The harness:* `walker_oracle.py` and `check_doc_examples.py` read `<test>.golden` only; `regen_vpr.py`, `rejections.py` and `mutate.py` do not skip
  a tie whose library is missing (`run_tests.unavailable_library`); `ci_profile.part_names` does not name the part `libcxx`: **without it Linux CI
  loses libc++ at the switch and nothing turns red;** `tests/long/vlibc/string_cxx_strcmp.cpp` is left out of the second pass without `--long`.
- *What flips with the default:* the self-test row "the default row is libc++" (`selftest.cpp`) and two asserts of `ci-linux.sh` with their pinned copies.
- *No libstdc++ row on Linux* (clang selects a GCC that is not measured, or one without headers): bootstrap stops; it never falls back to libc++ in silence.
- *CI:* one more assert, that the row `libstdc++-M` names `/c++/M` (audit T1, F4); `bootstrap.sh` needs `tomllib` (Python 3.11) on macOS (F5).

**Session 3 (part S):** `library_class_in` stays (0084 C6 reads it); only `reject_library_size` and its calls go. The value check must list the 34
wide-string rows of libc++ (EDG bug 0043) as known, by their text; the ways tried to bring such a value into code are in `step0/wide-tried/`.
**Session 4:** `--compiler=` accepts a row of the table only (2132); six more ABI switches of libc++ change a size (2136).

**How the shim was got right** (record 0083 item 4: seven texts): each wrong one was found by an attack and shown by a run. What helped: probe with the
driver up to the encoder, not with the front end alone (a rule for verified files refused a line that every probe had passed); `#undef` as well as
`#define` before the include; pairs of them; ask "was the platform's header really read?" and test that, not a name that the program can supply.
**How the `-I` rule was got right** (record 0011, the last amendment): a list of dangerous shapes failed in its first audit; comparing two readings held, once the
compared one was the compiler's own (without cerastes's attributes) and the files were compared too.

**macOS, never run:** the fingerprint check; the guards `_STDLIB_H_`, `_STRING_H_` (from the repository, not from an SDK); by counsel's reading the SDK's
`<string.h>` makes `memcpy`, `memset`, `strcpy` macros in the build and not in verify (0075 item 14): `#ifdef memcpy`, older, unsound if so; `<strings.h>` may
include `<string.h>` by name.

**From half B's Audit B (2026-12-28; repeated here for `std::streamoff`: verified by default, refuted with `--stdlib=libstdc++`, g++ and clang call the overload for `long`):** `g(std::streamoff{})`, `g(std::ios_base::openmode{})` and `g(std::messages_base::catalog{})` over overloads for `int`, `long` and `unsigned`, in evaluated code,
verify with libc++'s type while both compilers' binaries (libstdc++) take another overload: question 1617's kind, with more ordinary types than the three it names. **Session 2's switch closes them on Linux: make the three programs tests of
the switch** (must-verify with libstdc++'s overload, must-fail with libc++'s). Programs: `e_lib_*.cpp` of that audit, filed with half B's close.

## From M5b keep-written, half B, session b2: question 2043, answered (a) by the owner on 2026-12-28 (unsound; the row's next session)

The IL keeps the instance of a template of `<cerastes.h>`, not how its argument was written. **To build:** (1) an argument list that is written out on a function template of the header (`old`, `owns`, `reads`, `live` and the rest) is refused in every contract, the first one too: `a_routine::expl_template_arg_list_used` (`il_def.h` 12911) says so; not checked is whether it stands on the instance or on the template; no test that verifies writes one (three negative tests name `cerastes::old<int>` or `<T>`). (2) `cerastes::seq<..>` takes the name of a fundamental type or of a plain typedef only: by the row's scan of template arguments (`behind_operand`, `two_readings.cpp`). (3) In a contract written twice, `std::add_const<T>::type`, `std::add_const_t<T>` and `std::remove_reference<const X&>::type` as a function pointer's parameter: the front end takes the outermost `const` off and the trait's typedef with it; by the text, or by refusing a function type that a cast or `sizeof` writes there. Programs: `internal/pending/m5b-keep-written/b2/orch/oldarg/` (`w6.cpp`, `w1.cpp`, `w2.cpp`, `later3.cpp`), report `auditor-report-y2.md` there. The page (`annotations.adoc`, "Declarations that repeat a contract") states the gap until then. `search_constant` (`encode.cpp`) gives up at 64 nested constants without a finding: make it a finding (report Y2, issue 2; no program gets there).
