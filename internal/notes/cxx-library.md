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

## What session 2 found that the plan does not say (2026-12-28; read this before sessions 3 and 4)

**What stands.** Linux reads libstdc++ (the installation clang selects), the line says "; built with libstdc++ 16"; `VerifyConfig::cxx_libraries` (the chosen row first,
empty for C) is the one place that knows a library's own directories; a user's file of another row is refused; the second pass on libc++ is a stage of
`check.sh` and the CI part `libcxx`; `scripts/stdlib_macros.py` keeps the comparison of public macros.

**For session 3 (part S):**
- `reject_library_class_sizeof_wrong.cpp` is tied to libc++ for one session: part S removes it as the plan's §1 says.
- Record 0083 item 7's evidence has a tenth way (`decltype(std::conditional_t<(COND), int, long>{})`): closed by record 0084 C7 (v) in half B; its
  programs (`internal/pending/cxx-library/s2/audit-w1/` `sl3b`, `wv`, `sz`) are must-fail tests on the joined tree.
- `sizeof(std::vector<int>::iterator)` is accepted already: `library_class_in` looks only in `std`, and that class is in `__gnu_cxx` (Audit W1, note 6). half B's
  session measured it too (2026-12-28): refused with libc++, accepted with libstdc++, and the value is right for the named library: an unevenness, no known hole. When part S takes the size refusal
  out, decide whether what stays of `library_class_in` (0084 C6, and C7's operand walk) should go by the file's place (`of_cxx_library`, the front row of `cxx_libraries`) instead of the namespace.
  Audit S should look for an operand of C7 whose type name comes from `__gnu_cxx` or `__cxxabiv1` and which g++ and clang type differently: none is known.
- What differs between g++ and clang over ONE library is the question to ask of every value: glibc's `<wchar.h>` overloads, `noreturn` in clang's
  function types, `-O` macros, each compiler's own headers. Audit W1 and W2b compared types and `noexcept` of 259 + 98 library expressions and of 2,394 C functions.

- `declared_in_system` reads `decl_position`, which a redeclaration by the program moves (Audit W2b, note 5, by reading only; closed for the exception specification by 2149's rule): part S asks the library's place of the first declaration.
- `noexcept(2)` and `noexcept(1'0)` are accepted; all three compilers reject them (Audit W3, note 4). The directory check passes a `/usr/include/c++/16` that holds 15's files beside 16's own machine directory (W2b, note 4: no package gives this).

**For session 4:** the ABI switches (2136) are not measured yet; `CERASTES_BUILT_WITH_...` is a macro of `<cerastes.h>`, so record 0083 item 10 judges it: the line stands after
the program's own include.

**How the names rule was got right** (item 10; six reads: the advisor, two builders, Audit W2a, counsel twice): the rule on the program's text grew with every reader and still
missed the case without any unusual name (vlibc's header inside a namespace). What ends such a list is the third reading again: preprocess the program as its build has it, and compare.
The first question at the next rule of this kind is: *can the build's reading be made and compared?*

**Traps met:** `format.sh --check` and the lints read `git ls-files`: a new source file needs `git add -N` before the check means anything. A relink of
`build/cerastes` under a running self-test gives PermissionError: run classes on a frozen copy (`internal/pending/cxx-library/s2/tools/frozenclass.py`), whose fixture directories are
compiled in. `<experimental/simd>` under libstdc++ is a front-end internal error (#2656; exit 3, fail closed; not reduced).
**A rule on types is measured under both libraries.** The front end treats some names of `std` specially (`remove_const`, `remove_reference`, `enable_if` and others: `is_intrinsic_member`, set in one place of
`lexical.c` for a closed list) only where they stand directly in `std`: so in libstdc++ and never in libc++, whose names stand in `std::__1`. M5b's C7 was right for libc++ and missed a program under libstdc++;
only the joined tree showed it. The tool for it: every C++ test through the hook `silicon_timeout` against its `expect:` lines, under both libraries (`internal/pending/cxx-library/s2/join/scan.py`, the wide run: 13,433 runs in about ten minutes).
**Two late rules and an early one:** the comparisons of readings and `noreturn` report last. A test for one of them must hold nothing that an ordinary gate refuses (no `decltype` of a call of the library's, no string literal as an argument in C++ contracts):
nine tests of session 2 lost their point when record 0084's C7 and C8 came in, and were rewritten.

## Session 5 (question 2157, the owner's (a)): the program as each compiler reads it (questions 2040, 2154; unsound today)

**Why.** cerastes reads clang's copies of the headers that a compiler brings itself and predefines what clang predefines. GCC's differ in names, values, types and spellings, and `-O` adds macros. Session 2 built a rule on names,
texts and the front end's record of macro calls three times (branch `cxx-library-rule6`; Audits X3, X6, X7); its part on names is session 3's start by (a) of 2157, its part on pasting refused everyday programs. Twice in this row a
comparison of readings ended such a list (0011's `-I` rule, 0083 item 10).
**What the comparison needs** (counsel's third report corrects the first idea, which had one reading with GCC's macros and compared literals by value):
- *Several readings:* GCC's headers and predefined macros; clang's predefined macros too (11 of the 19 `__cpp_*` that differ, differ for clang alone); each with and without `__OPTIMIZE__`.
- *What may differ:* a token out of the expansion of a macro that was measured equal in value and type (the list of spellings: `INT_MAX`, `DBL_MIN`, which GCC writes with a cast), if it stands alone. Never "any macro of the table": that hides
  `bit_PKU` (4 and 8), which is question 2040 itself. Literals compared by value refuse an ordinary `DBL_MIN`.
- *Provenance:* which macro a token came from. The preprocessed text does not say it; the invocation records of each reading do, perhaps. That is the main question.
- `__has_builtin` and its kin are answered by the front end, so GCC's headers may take other arms here than under GCC.
**First step, a spike with this exit:** (i) the readings of 20 headers preprocess (they need not parse; `use_predefined_macro_file`, `cmd_line.c` 2562, `macro.c` 13469: whether our configuration can use it is not checked); (ii) the provenance is there without
an EDG change (else the owner's question); (iii) the 86 everyday programs of Audit X7 are accepted and the wrong ones of X3, X6 and X7 refused (`internal/pending/cxx-library/s2/audit-x3/`, `audit-x6/`, `audit-x7/`).
**Place:** after session 4 (the same files), beside M5, closed before S10. It needs a planning session, a record and the advisor's read. A machine without GCC's headers keeps the table.

**For session 3, by (a) of 2157:** cut the names part out of `cxx-library-rule6` (edg-backend H's report 1, last section: `report_pasted_spellings`, `PasteFacts`, `WrittenCalls`, their call and 13 of the 65 tests go). Kept: the names in code and in
conditions, a formed name by the readings' tokens, the program's own `#define`/`#undef` of the 82 names, an own entity with an `-O` name before `(`. New: `#ifdef`, `#ifndef` and `defined` are accepted for the `__cpp_*` names that every reading defines
(Audit X7, finding 4). Known and stated, or to decide there: an own `enum { bit_DE = 1 }` without `<cpuid.h>` is refused; `tolower` declared again with a contract verifies and does not compile at `-O2` (`audit-x7/ord7/c1.c`).
It was never compiled by itself: `--selftest`, the 52 tests, the wide run and the comparison with J1 under both libraries, the prover on the verified ones, the self-tests, one audit with the 86 everyday programs as a table. One audit and
one repair at most; then part S goes first.

## From M5b keep-written, half B, session b2: question 2043, answered (a) by the owner on 2026-12-28 (unsound; the row's next session)

The IL keeps the instance of a template of `<cerastes.h>`, not how its argument was written. **To build:** (1) an argument list that is written out on a function template of the header (`old`, `owns`, `reads`, `live` and the rest) is refused in every contract, the first one too: `a_routine::expl_template_arg_list_used` (`il_def.h` 12911) says so; not checked is whether it stands on the instance or on the template; no test that verifies writes one (three negative tests name `cerastes::old<int>` or `<T>`). (2) `cerastes::seq<..>` takes the name of a fundamental type or of a plain typedef only: by the row's scan of template arguments (`behind_operand`, `two_readings.cpp`). (3) In a contract written twice, `std::add_const<T>::type`, `std::add_const_t<T>` and `std::remove_reference<const X&>::type` as a function pointer's parameter: the front end takes the outermost `const` off and the trait's typedef with it; by the text, or by refusing a function type that a cast or `sizeof` writes there. Programs: `internal/pending/m5b-keep-written/b2/orch/oldarg/` (`w6.cpp`, `w1.cpp`, `w2.cpp`, `later3.cpp`), report `auditor-report-y2.md` there. The page (`annotations.adoc`, "Declarations that repeat a contract") states the gap until then. `search_constant` (`encode.cpp`) gives up at 64 nested constants without a finding: make it a finding (report Y2, issue 2; no program gets there).

## What session 3 found that the plan does not say (2026-12-29/30; read this before sessions 4 and 5, and before M5's planning)

**What stands.** `sizeof` and `alignof` of a class of the C++ library are accepted where the operand is the type (record 0083 item 7, (a) to (f)); `scripts/stdlib_values.py` holds 15,234 rows of `scripts/stdlib_values.txt` against
g++, clang and the front end over every library of the table (about two minutes at 8 jobs). Names on which the compilers' own headers or `-O` differ are refused (0011 (6)). Every template argument list of the program's text is read as written (0084 C9): a grammar of written types, no alias template, no trait and no
member type but a closed list of names inside a list. A library class whose layout the compilers or the front end may compute differently is refused by a walk over what it is made of ((f)), not by a list of names.
**M5 may verify over library classes, with five duties:** (1) C9 (i) (the function `record_written_names` in `encode.cpp`, the parser `WrittenLists` in `two_readings.cpp`) must be extended to the program's own templates, which are refused today, and to *function* templates of the library as soon as a call of one is accepted; a template's *parameter* must then count as a name that can hide a type (it is skipped now, and nothing reaches it); (2) the EDG option
`CREATE_LEXICAL_TYPEREFS` keeps every naming's argument list in the IL (`trk_template_arg_list`, `il_def.h` 9845; another IL layout, the owner's decision): worth a measurement before C9 grows, for it would replace the scan of tokens; (3) an
object of a library class (M7) opens `sizeof` of a program's class that holds one, which `reject_library_size` refuses by itself until rows stand behind it; (4) `sizeof(std::vector<T>)` in a program's template asks 0083 item 7 (a) again; (5) **item 7 (f) is owed
for the program's own classes and for every object of a library class (M7):** a base class, a `[[no_unique_address]]` member and a bit-field are each refused at a program's declaration today, and that refusal is what (f) leans on there.
**Two faults of the front end's layout, for a fork session** (`internal/pending/cxx-library/s3/edg-layout/`, each with every reader's value; the stock `cpfe` of our pin shows both; not tried on upstream main, so they have no number in `internal/edg_bugs/`): a `[[no_unique_address]]` member whose class ends in a
bit-field gets its whole size and more (`in_out_result<char, std::formatter<int>>`: 20 for 16), and an empty base is not looked for behind a union (`std::optional<std::optional<char>>` over libc++: 3 for 4). Mending them ends most of what (f) refuses over libc++, the default on macOS; g++ against clang++ stays.
**For session 4 (`--compiler=`, the build's check):** `scripts/stdlib_values.py` takes a row of the table: a compiler's answer that is another installation has no rows behind it. The values under the ABI switches (2136) can be measured with its row format.
**For session 5 (the program as each compiler reads it):** what is left to it: a macro's spelling seen by a paste or `#` (2154 (2)); a value test of `__cpp_*` that has one answer everywhere and is refused (`#if __cpp_structured_bindings >= 201606L`);
`#undef bit_SSE42`, then `bit_SSE4_2` (`internal/pending/cxx-library/s3/audit-N/r2/`; unsound, older); a fallback `#ifndef htons` where no header was read; an own `enum { bit_DE = 1 }` without `<cpuid.h>`.
**How it went.** The advisor's read before the code found the hole that would have made the commit unsound (a computed template argument), and trying it on `main` found the same hole there: *ask of every fact read from the IL which of several namings it is the fact of.* A count in a report is worth its filter: the "whole" scan of the names part read no C23 run (counsel). Both rules of this session failed their first
audit and the re-read after it, each time by a kind of program that the form of the rule could not see: a set of allowed tokens let a value pass that is made of type names, a grammar of types let a type pass that is computed from types. **A rule that lists what is allowed must be asked what the allowed things can be combined to.** Four re-reads in a row then found ways to *reach* a list that the rule did not look at (a class defined under a qualified name, a namespace opened before its header, an unnamed namespace, a using-declaration read too short): *where a rule applies is as much an allow-list as what it allows; next time write it the other way round, every list judged unless a reason not to is shown.* The front end rejects one class of libc++
(`std::__arm_array_cookie`, `__aligned__` in its text, its error 1881; fail closed; not reduced).
**Stop a process only through `internal/pending/cxx-library/s3/tools/stopours.sh`.** An agent's `kill` on the group of an empty process id ended the owner's desktop and two sessions on 2026-12-29 at 20:40:51Z: `ps -o pgid=` without an id lists every process of the user.

## What session 4 found that the plan does not say (2026-12-30; read this before session 5)

- **A compiler's own configuration can carry a switch of the library** (a wrapper, a spec file, a `CXX` with flags): `--compiler=` reads the switches that the answer shows (`library_switches()`, `src/driver/cxx_library.cpp`), and only those. A switch that is not on the list is not seen.
- **One list, two places:** `library_switches()` and the two check macros of `<cerastes.h>`; the driver's self-test reads both and compares. A new name goes into both, one line each. How a name is measured: `internal/pending/cxx-library/s4/il-analyst-1/`.
- **clang prints a framework directory's mark in the same words as a directory whose name ends in "(framework directory)".** On Linux any such entry is refused; on macOS only one that does not stand last.
- **A line that only cerastes reads protects nothing.** The check's exemption therefore looks at the groups and the includes around it. What cerastes does not read (a header under `#ifndef __CERASTES__`) can still disarm it: stated in record 0083 item 6.
- **A landing worktree with linked submodules** needs bootstrap's stamp files (`build/doc-npm.stamp`), or two classes of `test_run_tests.py` fail for the tree's sake; and `git status` fails there without `--ignore-submodules=all`, so a guard on it says nothing.
