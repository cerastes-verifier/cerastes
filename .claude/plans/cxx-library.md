# The C++ library that the build links: cerastes reads libstdc++ on Linux, says which, and the size refusal ends (four sessions, likely five; three before M5): plan

Planned 2026-12-26 on the branch `cxx-library` and approved by the owner the same day; measured on the pin move's
Commit 3 (`9ee8ac2ba2`); the planning commit stands on that row's close (`f4300ee669`). Repository copy:
`.claude/plans/cxx-library.md`. Record **0083**; questions **2100 to 2124**. **It runs after the cerastes half of "keep
what was written"** (`.claude/plans/m5b-keep-written.md`, record 0084) **and before M5 verifies a program over a library
class** (the owner, in this planning's order).

## Context

**Why.** cerastes reads libc++ on every platform (on Linux through a wrapper `clang++-21 -stdlib=libc++`,
`scripts/bootstrap.sh` 453 to 467). An ordinary Linux build, by g++ or clang++, reads and links libstdc++. A size, a
type or a macro that comes from the library is then another library's: `sizeof(std::string)` is 24 here and 32 in the
program, and `char a[32] = {}; a[sizeof(std::string)] = 7; return a[24];` verified (question 1615). Since the pin
move's Commit 3 `sizeof` and `alignof` of a library class are refused as a stopgap (record 0020, amendment of
2026-12-26, item 6; the owner: "A, but we need to fix this"); 1617 (enumerations and member types, a value without any
`sizeof`) is stated as open with this row as its home.

**What a user gets.**
- On Linux cerastes reads libstdc++, the newest installed, by default; `--stdlib=libc++` or `--stdlib=libstdc++-15`
  chooses another; `--compiler=g++-15` asks the compiler he builds with. macOS reads libc++ as before.
- The success line of a program that read the C++ library ends "; built with libstdc++ 16".
- One line in the program, `CERASTES_BUILT_WITH_LIBSTDCXX(16);`, makes cerastes and every ordinary compiler refuse the
  file under another library, another version, or a build that sets one of the library's ABI switches.
- `sizeof` and `alignof` of a library class are accepted again, with the build's value; 1617 is closed.
- `std::malloc` through `<cstdlib>` alone keeps vlibc's contracts under libstdc++ too.

**The owner's answers at this planning** (`internal/questions.md`, "The planning of the C++ library row"):
- **2100** Spikes: "All three here, 2 runs".
- **2101** How cerastes is told: **an option with versions, and the compiler's own answer** (the widest of four).
- **2102** The success line names the library **when the translation unit read a file of it**; else today's line.
- **2103** A mismatch is **stated, refused where cerastes sees it, and a program may carry a check for the build** (opt-in).
- **2104** On Linux everything runs on libstdc++; **the C++ tests that include a C++ library header run again on
  libc++**; a test of one library's own macros or values is tied to it; a golden that names the library is kept per library.
- **2105** The refusal of 1615 ends **in this row**, with a permanent check of the values and one Fable audit.
- **2106** The `expect:` and golden changes of §1 are **approved as listed**; whatever else Step 0 finds is one question
  then, and only those tests wait.
- **2121, 2123** `<cstdlib>` keeps vlibc's contracts by **the exact forwarder**: a `cstdlib` in vlibc's shim directory
  that sets libstdc++'s own pass-through macro around its include of the shim, and the shim's headers forwarding
  before their guard; the search order stays; **a permanent check** compares the global namespace that cerastes sees
  after each way of including the header with g++'s and clang's. (Two earlier designs were unsound, each found by a
  cold read and confirmed by a probe: the shim after the library's directories, and a plain forwarder.)
- **2120** `tests/vlibc/negative/reject_guard_defined_before_stdlib.c` **becomes C only** (with the exact forwarder a
  C++ program that defines vlibc's guard still reads glibc's header, and its own `void exit(int);` gets the front
  end's warning).
- **2122** A build that sets the library's ABI switches (`-D_GLIBCXX_DEBUG`: `std::vector<int>` 56 bytes for 24) is
  **stated as another program, and the check line refuses it**.

**Settled by the planner, for his review** (each fails closed or has no soundness content):
- **2107** is void (it was the shim's place). **2108** Plain `libstdc++` is the GCC installation that clang selects (the newest; every program loads its
  `libstdc++.so.6`). `libstdc++-<N>` names any installation bootstrap found. One libc++: the installed clang's.
- **2109** `--stdlib=` and `--compiler=` are refused for a C program (`--std=c23`), and given twice.
- **2110** `--compiler=<program>`: cerastes takes **only the C++ library's directories** from its answer; an answer
  whose other directories are not cerastes's own (a sysroot, a cross compiler, another target) is refused. With
  `--stdlib=libc++` or `libstdc++` the compiler is asked with `-stdlib=` (g++ refuses that flag: its error is the
  refusal); a version with `--compiler=` is refused.
- **2111** The check is spelled `CERASTES_BUILT_WITH_LIBSTDCXX(<major>)` and `CERASTES_BUILT_WITH_LIBCXX(<major>)` (two
  macros: one that pastes the library's name is refused by the macro rules, tried), written after the includes.
- **2112** A read of the library's identity macros in a verified file stays refused (group C), with a true text. The
  library's part of the stated residuals (group F's `__cpp_lib_*`, "the library's configuration", a system macro whose
  definition differs between the libraries) closes by the switch; their compiler part stays M8's (question 672).
- **2113** Goldens per library are `<test>.libc++.golden` and `<test>.libstdc++.golden`; a test without them keeps
  `<test>.golden`.
- **2114** The second run is a second pass of the harness (`run_tests.py --stdlib=libc++`) over the tests whose own
  text has an `#include <name>` without `.h`; it is not a new mode.
- **2115** Sessions 1 to 3 are what M5 waits for; session 4 (the compiler's answer, the build's check) runs beside M5.
- **2116** No EDG change and no fork commit; in vlibc exactly 2123's change with vlibc's own rules and tests for it. A
  need for more is a stop.
- **2117** Fable (1401): the advisor reads §2 as record text before Commit R; Audit P (the forwarder) in session 1;
  Audit S (the refusal's end) in session 3; Audit C (what is taken from a compiler's answer) in session 4.
- **2118** No tutorial chapter: an option and a statement, not a verification concept (counsel confirms at the close).
- **2119** `vlibcpp` builds with `-stdlib=libc++` "because cerastes reads libc++": the owner's to change after session
  2 (the handoff passages).
- **2124** libstdc++ 14 (CI's `ubuntu-24.04` profiles) is not installed here and is unmeasured: Step 0 measures it in a
  container; a header that the front end does not read there is a question, not a guess.

**What the planning measured** (`internal/pending/cxx-library/planning/`: data, scripts, surveys, both cold reads; on
the committed `9ee8ac2ba2`, with scratch drivers that differ only in the C++ directories and the vlibc compiled in):
1. **The front end reads libstdc++ as it is.** Every top-level standard header parses alone in the driver's
   configuration without an error or a warning: 117 of 117 of libstdc++ 16, 111 of 111 of 15.
2. **Values.** Of 598 compile-time values **79 differ between libc++ 21 and libstdc++ 16** (30 sizes;
   `std::endian::little` is 0xDEAD and 1234; `std::streamoff` is `long long` and `long`); **none between libstdc++ 15
   and 16, none between clang 21 and g++ 15/16 over one libstdc++.** Read as static assertions, the front end gives
   every row the verdict that clang and g++ give over libstdc++; over libc++ it differs from clang on three (`compare`:
   it folds `__builtin_memcmp` to the bytes' difference; keep-written's fork half changes that).
3. **Macros.** `__cpp_lib_*`: 14 names differ between the libraries, 4 between libstdc++ 15 and 16, 2 between clang
   and g++ over 16, 1 between the front end and clang (`__cpp_lib_modules`). libstdc++ 15 brings 457 public C macros
   that 16 does not. `#ifdef __cpp_lib_atomic_shared_ptr` verifies today with libc++'s answer (`probes/m01.cpp`).
4. **Which libstdc++.** `g++` reads 15; `g++-16` and `clang++-21` read 16; EDG's scrape tool on plain `clang++-21`
   gives 16's list, through a wrapper with `--gcc-install-dir=` 15's. CI's `ubuntu-24.04` profiles presumably give 14.
5. **Tests** (the 7,942 C++-mode tests that include anything: 435 `.cpp`, 7,507 `.c` read as C++; libc++ as today
   against both libraries with the exact forwarder). Under libc++ nothing differs but the guard test (2120). Under
   libstdc++ 16, 24 `.cpp` tests and the guard test differ in Viper or text; with the prover **exactly §1's ten fail
   their `expect:` lines, and the guard test's C++ run** (`planning/README.md`, "The last comparison").
6. **The global namespace** (`planning/s3/fp/`): a fingerprint (is `abs(1L)` a `long`, is `div(1L, 1L)` an `ldiv_t`,
   which header guards are defined) after 13 ways of including the header, read by g++ 16, clang 21 and cerastes.
   Today's vlibc: equal in all 13 under both libraries, and under libstdc++ `std::malloc` through `<cstdlib>` alone
   has no contract (six tests, `call_without_contract`). A plain forwarder: 4 of 13 differ under libstdc++
   (`sizeof(abs(1L))` 8 for 4). The exact forwarder: equal in all 13 under both, and the six tests have their contracts.
7. **The build's check** works in g++ 15 and 16 and clang 21 over both libraries; under cerastes a wrong library or
   version is the front end's own error, and the matching line is refused by `config_macro_read` ("its replacement
   list reaches the macro `_GLIBCXX_RELEASE`") until the reader exempts it.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library && claude --agent
  orchestrator --model opus --effort xhigh`, first message `The C++ library row, session 1, from Step 0
  (.claude/plans/cxx-library.md)`.
- **Start condition:** `main` holds the pin move's close and half B of keep-written. If not, stop and tell the owner.
  Then `git -C <W> merge main` (never a rebase; `handoff.md`: `main`'s text plus `planning/handoff-passages.md`;
  `status.md` and `questions.md`: every entry).
- **Worktree** `W` = `.claude/worktrees/cxx-library`, branch `cxx-library`; no submodules and no build: `git -C W
  submodule update --init --reference` against the main checkout's modules, then `scripts/bootstrap.sh`. Session
  directory `S = build/cxx-library/s<k>`; kept reports in `internal/pending/cxx-library/s<k>/`. **Never `cd` into a
  worktree.** vlibc's clone: `/home/matt/Documents/cerastes/vlibc` (`main` holds the pin `3d992b4`; read its
  `CLAUDE.md` first: its rules on the shim directory and on every header's shape change with part P; the owner pushes).
- **Machines:** the handoff's §4 binds (at most 20 concurrent verifier runs over all sessions and agents together, 10
  heavy; every prover run in a memory-limited scope, slice `cerastes-cxxlib.slice`).
- **Tools:** `internal/pending/cxx-library/planning/tools/` (`conf.sh`: the driver configured again with other C++
  directories and another vlibc; `vlibc-exact/` (the tried `cstdlib` and the two headers) and
  `vlibc_contracts-spike.diff`; `diff_run3.py`: the no-prover comparison of two or three drivers; `harness.py`:
  `run_tests.py` on a scratch driver; `fp/run.py`: the fingerprint; `values.cpp`, `asserts.py`; `sweep.sh`): they
  hard-code the planning's scratch paths: **copy and re-point, never run as they are.**
- **Read at start** (about 115 KB with the handoff at its present 53 KB): this plan; `internal/handoff.md`;
  `internal/notes/cxx-library.md`; record 0011 items 2, 3 and 9 and item 4's first paragraph; 0020's amendment of
  2026-12-26, item 6; 0046 items 2 to 4. To the briefings only: `planning/README.md`, the surveys and the cold reads;
  record 0011 item 4's "No configuration macro read in a verified file"; 0031 item 3; 0053 item 1; of
  `tests/README.md` the sections on `// verify-options:`, modes and platforms, and goldens; vlibc's `CLAUDE.md`.

## 1. Scope, with each part's consumer

| Part | What | Consumer |
|---|---|---|
| **E** | Step 0: the comparison on the tree the row starts from | 2106; keep-written changes the same tests and moves the pin |
| **R** | record 0083 and the amendments (§2) | invariant 6 |
| **T** | the table of installed libraries; `--stdlib=`; the harness's tie and second pass; the default unchanged | 2101, 2104; parts W, S |
| **P** | vlibc's exact forwarder and its pin; the fingerprint check | 2123; `std::malloc` through `<cstdlib>` (`installation.adoc` 301) |
| **W** | the switch: Linux reads libstdc++; the success line; ties, goldens, counterparts; texts; pages | 2102, 2104; M5a's `std::integral` under both libraries |
| **S** | the refusal's end, 1617's tests, the permanent value check | 2105; M5's programs over library classes |
| **C** | `--compiler=` | 2101 |
| **B** | the build's check, with the ABI switches | 2103, 2122 |
| **D** | pages complete, records' "As built", the close | invariant 8 |

**Changes approved (2106), each only with exactly this outcome at Step 0; any other changed `expect:` line is a stop.**

| File | From | To |
|---|---|---|
| `tests/scalar/negative/reject_library_class_sizeof_wrong.cpp` | five `rejected cerastes-unsupported_expression` @ L17, L26, L36, L45, L55 | the file goes with the refusal (part S). In its place, each tied to its library: `tests/scalar/library_class_size_libstdcxx.cpp` and `..._libcxx.cpp` (the size verifies: 32 and 24; alignment 8; through a reference and an alias), twins in `negative/` that claim the other library's value (`error postcondition`), and `negative/library_class_size_write_behind_libstdcxx.cpp`: `rejected subscript_out_of_range` at the two writes |
| `tests/annotations/negative/`: `config_read_cpp_isascii`, `config_read_cpp_libcpp_clang_ver`, `macro_channel_libcxx_code`, `macro_channel_libcxx_nested`, `pp_lone_quote_relex`, `pp_system_macro_libcxx`; `tests/scalar/negative/`: `reject_mode_query_names`, `reject_constant_dropped_bound_wrong`, `reject_constant_dropped_sizeof_wrong` (`.cpp`) | run under the default library | every `expect:` line as it is; a new line `// verify-options: --stdlib=libc++` |
| `tests/vlibc/negative/reject_guard_defined_before_stdlib.c` (2120) | `// mode: c23, c++20` | `// c-only:` with the reason; its `expect:` line as it is |
| the ten goldens under `tests/il/` that name `std::__1::integral` (`contrast/not_integral`, `g1/check1_inc`, `check2_uninstantiated`, `check3_instances`, `check4_constraints`, `inventory/ops`, `verifast-plain/integral`, `integral_fallback`, `integral_per_instantiation`, `integral_wrong_spec`) | `<test>.golden` | renamed `<test>.libc++.golden`, content unchanged; ten new `<test>.libstdc++.golden`: the same text with `std::` for `std::__1::` (45 lines) |

**No change, measured:** 14 tests whose Viper or message text differs and whose outcome holds under both
(`macro_channel_feature_libcxx` and its twin, `macro_channel_libcxx_nested_ok`, `lit_has_include_system` and twin,
`constant_written_library_header` and twin, `mode_query_system_headers` and twin, `reject_sizeof_std_array`,
`reject_skipped_integral_constant`, `reject_skipped_is_same_array`, `vlibc/array_shim` and twin); the six `<cstdlib>`
tests (with the forwarder); the tests of other kinds that include a C++ library header (three
`frontend-ok`, one `frontend-warning`: they pass under both and cannot carry a tie). The first three of the 14 define
a macro that only libc++ reads: they are tied to libc++ too, with no `expect:` line changed.

**Rows of the scripts' self-tests that pin libc++** (expectations too; the same rule): in `scripts/test_run_tests.py`,
`test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp` (19845: it defines glibc's and libc++'s
guards; under libstdc++ the library's `<cstdlib>` then finds no C declarations: its counterpart pins exit status 2) and
`test_a_system_headers_own_events_are_accepted_beside_the_programs` (20240: a `_Pragma` event from `<vector>`, which
libstdc++ has none of) are tied to libc++, each with a libstdc++ counterpart that says what libstdc++ does; the pinned
copies of `ci-linux.sh`'s lines (5915 to 5969 and their mutation rows) follow the script. **Any other self-test row
that fails when the default changes is a stop** (to counsel if it pins a text, to the owner if it pins an outcome).

**New tests owed with their parts** (each rule one must-verify and one must-fail, invariant 2): the libstdc++
counterparts of the tied files where libstdc++ has the like (`_GLIBCXX_ASSERTIONS` defined before `<array>`; a
libstdc++ macro used in its own code met by a program macro; `std::__is_constant_evaluated`; `_GLIBCXX_RELEASE`
read), found by the il-analyst; where it has none, the tied test's comment says so. A test that holds a value of one
library is tied to it, and to `platform: linux` when the library is libstdc++. No test pins a version but through a
tie `--stdlib=libstdc++-<N>`, which is skipped by name where `<N>` is not installed (CI's profiles).

## 2. Rule texts (filed as record 0083 at Commit R; revised only by the audits)

1. **The library is a fact of the installation, chosen per run.** Bootstrap asks the emulated clang for the search list
   of each C++ library it finds, with EDG's own scrape tool as today: libc++ (`-stdlib=libc++`), libstdc++ as clang
   selects it, and libstdc++ of every other GCC installation that clang lists and that has headers
   (`--gcc-install-dir=`). Each row has the library's name, its major version (the compiler's own `_GLIBCXX_RELEASE` or
   `_LIBCPP_VERSION / 10000`, asked with `-dM -E`), the directories that are the library's (those not in the C list)
   and the whole list. The table is compiled into the driver (record 0011 item 3). macOS has one row, the SDK's libc++.
2. **`--stdlib=`** takes `libstdc++`, `libstdc++-<N>` or `libc++` (record 0011 item 2's list amended). The default is
   `libstdc++` on Linux and `libc++` on macOS. Refused with exit status 2 and the list of what is installed: another
   word, a library or version without a row, `libstdc++` on macOS, the option for a C program, the option twice.
3. **`--compiler=<program>`** (C++ only; 0011 items 2 and 3 amended: the one tool that a user names per run, found on
   `PATH` unless its name holds a `/`). The driver runs it once (`-x c++ -std=c++20 -E -dM -v -`, the one line `#include
   <version>` on its standard input, `-stdlib=` when 2 named a library without a version; 10 s; its own process
   group). The search list is read from its diagnostics, the version macro from its output. **The compiler's own
   directory is the first entry that holds `stdarg.h`; the entries before it are the library's:** at least one, each
   existing, the first holding `cstddef`. The entries after it must be cerastes's C directories after cerastes's own
   resource directory, in cerastes's order. Anything else is refused: a program that cannot be run, exits with an
   error or answers nothing, no library entry, another tail (a sysroot, `-m32`, a cross compiler). The front end still
   emulates clang 21; what a g++ build defines otherwise as a compiler stays record 0011 item 4's.
4. **The search order does not change; vlibc changes so that every route ends in the shim and adds nothing.** (a)
   The shim directory gets `cstdlib`: under a guard of its own, `#include_next <cstdlib>`, then `#include <stdlib.h>`
   between `#define` and `#undef` of `_GLIBCXX_INCLUDE_NEXT_C_HEADERS`, the macro by which libstdc++'s own `<cstdlib>`
   passes through its `stdlib.h` wrapper (that `<cstdlib>` says `#include_next <stdlib.h>` and so passes a first-placed
   shim by; without the macro the forwarder reads the wrapper's `using std::abs;` for a program that wrote only
   `<cstdlib>`). (b) `stdlib.h` and `string.h` of the shim do their `#include_next` before their guard, so
   that a later `<stdlib.h>` still reaches the library's wrapper. **The property, kept by a check in `check.sh`
   (`scripts/shim_fingerprint.py`, over every row of the table):** after each way of including the header, alone and
   in pairs, cerastes sees the global names and header guards that g++ and clang see with only `-I <vlibc>/include`,
   plus the contracts. `scripts/vlibc_contracts.py` and `check_vlibc_headers.sh` admit exactly the name `cstdlib`
   beside `*.h` (record 0046 items 2 to 4 amended: the routes; "nothing else may be there"; what a predefined guard
   gives). Not covered, fail closed: a header that reaches the C header by `#include_next` without `<cstdlib>`
   (`bits/std_abs.h` from `<cmath>`): no contract until the program includes `<stdlib.h>` or `<cstdlib>`.
5. **The success line** of a translation unit that read at least one file under the library's directories ends
   "; built with libstdc++ 16" ("libc++ 21"), inside the parentheses, after the sentence on functions defined
   elsewhere and after "trusts the contracts of N asm statements" when MA A2 has landed; MA A1's flags join it by its
   own plan. The version is the row's, and it is checked against the version macro that the library's header defined
   in this run: a difference is an internal error. A unit that read none prints today's line. (0011 item 9 amended.)
6. **The build's check.** `<cerastes.h>` defines, in C++, `CERASTES_BUILT_WITH_LIBSTDCXX(major)` as
   `static_assert(_GLIBCXX_RELEASE == (major), "this program was verified with libstdc++ " #major)` and
   `CERASTES_BUILT_WITH_LIBCXX(major)` on `_LIBCPP_VERSION / 10000`, for cerastes and ordinary compilers alike. The
   same assertion tests a closed list of the library's ABI switches where the line stands (2122): a name that the
   library always defines by its value (`_GLIBCXX_USE_CXX11_ABI == 1`, `_LIBCPP_ABI_VERSION == 1`), a name that is
   undefined by default (`_GLIBCXX_DEBUG`, `_GLIBCXX_DEBUG_PEDANTIC`, `_GLIBCXX_PARALLEL`) by its spelling (an undefined
   name stringifies to itself); the il-analyst completes the list from both libraries' configuration headers. Under
   another library the version macro is no name and the file does not compile; under another version or with a switch
   the assertion fails (so does a library configured with the old ABI as its default: stated); before any library
   header it does not compile. In cerastes those are the front end's own errors. The reads of the version macro and
   of `_LIBCPP_ABI_VERSION` through these two macros are the only reads of a listed macro that `config_macro_read` lets
   pass, **and only when no macro of the program takes part in the expansion** (as lemma rule R10 judges; `#define
   static_assert(c, m) int v = (c)` before the line must stay refused). Opt-in (2103).
7. **The refusal of record 0020's amendment, item 6, ends.** A size, an alignment, a type's width, an enumerator or a
   macro that comes from the library is the value of the library named in the success line. What supports it: fact 2,
   kept as a check in `check.sh` over every row of the table (`scripts/stdlib_values.py`: the compilers print the
   values, the front end, clang and g++ read them as assertions; **a row on which the front end's verdict differs from
   a compiler's is red**). 1617 closes with it. `noexcept` of a library call stays refused (keep-written's C6).
   **Stated, not closed:** a build that defines one of the library's ABI switches is another program (2122: cerastes
   takes no `-D` of a reserved name; only rule 6's line stops such a build); a value that the front end folds otherwise
   than the compilers over one library (whatever keep-written's fork half leaves); a macro that a compiler's features
   decide (group F's compiler part: `__cpp_lib_modules`, `__cpp_lib_is_layout_compatible`,
   `__cpp_lib_is_pointer_interconvertible` today; M8).
8. **Texts that become false are corrected:** `config_macros.cpp`'s "cerastes reads libc++, and a build may read
   libstdc++" (group C: the macro names the C++ library, and the program would read another under another library),
   group H's sentence on libstdc++, record 0011 item 4's "the SDK, libc++", records 0030, 0031 item 3, 0053 item 1,
   0001. Group H is measured again per library before its text changes; **a name that would change group or outcome
   is a stop.**
9. **Not built, with homes.** A sysroot or cross compiler behind `--compiler=` (refused; M8). MSVC's library (M8). A
   required check line (the owner chose opt-in). More than one libc++. The identity macros accepted outside rule 6 (no
   consumer). `--compiler=` as the default.

## 3. The sessions

**Session 1: Step 0, R, T, P (nothing a user sees changes but two options and `<cstdlib>` under a non-default library).**
- **Step 0 (edg-backend-A, il-analyst; no commit).** Bootstrap `W`. With the planning's tools re-pointed: three
  scratch configurations of the base (libc++ as it is; libc++ and libstdc++ with `tools/vlibc-exact/` in a scratch
  copy of vlibc), the no-prover comparison over every C++-mode test that includes anything (about 7,900 tests), the prover on
  those that differ. **Outcome table against §1** and against `planning/README.md`'s last comparison: the same failing
  tests (less those that keep-written removed), the same "differ but hold" list, nothing new under libc++. A tie of §1
  whose test no longer exists drops out; any other failing test is 2106's one question. Also, again (the pin and the
  packages have moved): `sweep.sh`, the value probe and the fingerprint, for libstdc++ 16 and 15 here and for 14 in an
  `ubuntu:24.04` container (2124). A header that no longer parses, a row on which the front end and a compiler differ
  over libstdc++, or a fingerprint that differs is a stop.
- **Commit R.** Record 0083 (§2, the advisor's Fable read first) and the amendments' drafts.
- **Commit 1, part T.** edg-backend-A: `scripts/bootstrap.sh` §6, `cerastes-fe.sh`, `cpfe.sh`, `ci-linux.sh`,
  `ci_toolchains.toml`, `src/driver/CMakeLists.txt`, `tool_paths.h.in`, `verify_main.cpp` (the usage text, the option,
  `build_edg_command`, `--version`), `selftest.cpp`. test-mutator: `scripts/run_tests.py`: `--stdlib=` in
  `VERIFY_OPTIONS_ALLOWED` as a pattern (`libstdc++-<N>` too), the installed rows from a variable of `build/env.sh`;
  a tied test skipped by name on a host without its library and never run by the second pass; its native runs read
  the tied library (clang with `-stdlib=libc++` or `--gcc-install-dir=`, GCC only when its major is the tie's), so
  the rule that a positive test carries `native-ok` stands; the pass itself (`--stdlib=libc++`: tests filtered where
  the platform skip stands, after the orphan and twin checks; the option on every C++ verify and front-end command;
  a `vpr` directory of its own under `build/`, not linted; goldens by library, the orphan rule knowing the other
  library's files); `run_contracts.py` skips tests tied to libc++; `check_parts.py` and `test_check_parts.py` (the pass
  as a part, Linux only); `test_run_tests.py`: the pinned copies of `ci-linux.sh`'s lines. `check.sh` does not call
  the pass yet. **The default stays libc++.** Net: byte-identical regeneration of the whole corpus and the same rejection texts
  (`scripts/rejections.py`) against the base. New tests, tied: one verified program over `<string_view>` under
  `--stdlib=libstdc++` with its twin; rule 2's refusals as driver self-test rows.
- **Commit 2, part P.** edg-backend-B, in vlibc's clone (one commit; the owner pushes): `include/vlibc/cstdlib`,
  the two headers' `#include_next` before their guard, vlibc's `CLAUDE.md` sentences on the shim directory and the
  headers' shape, its tests for both. Here: `third_party/vlibc`'s pin; `scripts/vlibc_contracts.py` and
  `check_vlibc_headers.sh` (the one name; the forwarder is C++ only there); record 0046; `installation.adoc` 301.
  test-mutator: `scripts/shim_fingerprint.py` with its self-test, in `check.sh`'s static stage (the planning's 13
  forms and `<string.h>`'s like; the il-analyst adds names); §1's guard test; tests tied to libstdc++: `std::malloc`
  and `std::free` through `<cstdlib>` alone (verified; a double free is `error invalid-free`), unqualified `abs(1L)`
  after `<cstdlib>` alone and after `<stdlib.h>` (the planning's `b2_*`, `b3_*` probes), `#define VLIBC_CSTDLIB` before
  `<cstdlib>` (rejected at the program's own call). Net: the comparison against the base under libc++ and libstdc++
  (expected: `planning/README.md`, "The last comparison"; anything else is a stop). **Audit P (Fable):** a route or a
  predefined guard by which cerastes sees a declaration, an overload or a macro that the build does not, or the reverse.
- **Close of session 1:** status, handoff; the full check (joint with a session that ends that day, else its own).

**Session 2: W.**
- **Commit 3.** edg-backend-A: the default by platform; `pipeline.h`, `pipeline.cpp` 100 to 103 and
  `PipelineOptions` (one field); `verify_main.cpp` beside `po.functions`; `selftest.cpp` beside 1351. edg-backend-B:
  the fact "a file under the library's directories was read" and the version macro's value, from the back end
  (`src/backend/system_read.cpp`'s walk of the files, `verify_config.h`: the library's directories in, the two facts
  out through `cfg.out`); `config_macros.cpp` 271 and 277 (texts only); `two_readings.cpp` `is_mode_query`
  (libstdc++'s own names, if the function still stands). test-mutator: §1's ties, renames, new goldens, counterparts
  and self-test rows; `check.sh` and `check_parts.py` run the second pass on Linux (about 125 runs; keep-going's
  report names it); `ci_profile.py` if a profile's exclusions name a moved test. il-analyst: libstdc++'s macros for
  the counterparts; group H per library; the ten new goldens against `--il_display`. Pages: `verifying.adoc` (1370, 1589, 1641, 1670 and a section "Which
  C++ library"), `installation.adoc` (45 to 52, 294 to 313), `dev/building.adoc`, `dev/testing.adoc`, `README.md`,
  `tests/README.md` (the tie, the second pass, goldens per library). Net: C mode byte-identical; C++ mode: exactly
  Step 0's table; both passes green.
- **Close of session 2:** the full check; the handoff asks for the push that shows macOS.

**Session 3: S (then M5 may verify over library classes).** *Added on 2026-12-28 (question 2157 (a)): it begins with the names of `cxx-library-rule6`; a session 5 closes the macros on which GCC and Clang differ:
`internal/notes/cxx-library.md`, "For session 3, by (a) of 2157" and "Session 5". Question 2043 (a) too, with the owner's word.*
- **Commit 4.** edg-backend-B: `src/backend/encode.cpp`: `library_class_in` and `reject_library_size` go, with every
  call that keep-written left (`reject_computed_sizeof_operand`, `bound_form`'s operand branch). test-mutator: §1's
  first row; 1617's programs as tests per library (`std::filesystem::perm_options`' size,
  `std::messages_base::catalog c = 3000000000`); a class of the program that holds a library member;
  `scripts/stdlib_values.py` with its self-test, in `check.sh`'s static stage. Record 0020's item 6 marked "ended by
  0083 item 7"; `verifying.adoc` 2014 to 2019 and rule 7's "stated, not closed" on the page. **Audit S (Fable):** a
  library-dependent value that an accepted program reads and that the front end computes otherwise than g++ or clang
  over the same library (layout with empty bases and `[[no_unique_address]]`, alignment, bit-fields; enumerators;
  what keep-written's positive rule lets through), and what the refusal covered that nothing covers now.
- **Close of session 3:** the full check (joint if possible); `main` by the owner's fast-forward; `plan.md` says that
  M5 may verify over library classes.

**Session 4: C, B, D (a lane beside M5).**
- **Commit 5, part C.** edg-backend-A: `verify_main.cpp` (the option, `ask_compiler`, rule 3's refusals).
  test-mutator: fixture compilers under `scripts/testdata/compiler_fixture/` (scripts that print canned answers: g++
  15's, clang's with libc++, a sysroot's, `-m32`'s, nothing, an error, one that sleeps), allowed by name in `//
  verify-options:`; a self-test with the host's real g++ and clang where `build/env.sh` names them. **Audit C
  (Fable):** an answer from which cerastes reads another library than the compiler.
- **Commit 6, part B.** edg-backend-B: `include/cerastes.h` (rule 6); the exemption where `config_macro_read` follows a
  macro's replacement list (`config_macros.cpp`, `annotation_checks.cpp`), with the program-macro condition.
  test-mutator: the matching line verified under each library (tied to a version; `native-ok` by the tie's rule); a
  wrong library, a wrong version, a line before the includes and the `#define static_assert` program rejected; a
  self-test that compiles the right pair, each wrong pair and each ABI switch with the host's compilers. Pages:
  `annotations.adoc` (the macro table and its count), `ordinary-compilers.adoc`, `error-messages.adoc`.
- **Commit 7, part D:** the section complete, every example a test; records' "As built"; notes; the close and its full check.

**Split points:** after each commit; a session stops at the first one after about 10 hours or after a compaction.
Session 1 is the fullest: if it stops after Commit 1, part P is session 2's first and the row is five sessions.

## 4. Functions and files shared with other sessions

| File, function | Other session | Rule |
|---|---|---|
| `encode.cpp` `bound_form`, `reject_computed_sizeof_operand` (the calls of `reject_library_size`) | keep-written half B (its C4 keeps "a library class's size" refused in `bound_form`'s operand branch) | it lands first; part S removes every call left and both functions |
| `encode.cpp` `constant_as_written`, `kept_constant`, `bound_constant`, `reject_bounds` and their readers | keep-written; S15 | not touched by this row |
| `two_readings.cpp` `is_mode_query` | keep-written (the text gates stay as a second net) | part W adds names only |
| `verify_main.cpp` option parsing and usage, `build_edg_command` | MA A1 (`-mbmi2` and kin) | independent options; the later lander keeps the other's lines |
| `verify_main.cpp` `verify_command` (the gates) | keep-written | not touched by this row |
| `pipeline.cpp` 100 to 103, `PipelineOptions`, `selftest.cpp` 1351 | MA A2 (asm count), MA A1 (flags) | rule 5's order; each keeps the others' text byte for byte |
| `run_tests.py` `VERIFY_OPTIONS_ALLOWED`, `native_command` | MA A1 | independent entries |
| `config_macros.cpp` | MA A1 (feature macros) | texts and one exemption here; no table row moves without a stop |
| `scripts/bootstrap.sh` §6, `ci-linux.sh` | keep-written (the pin only) | none |
| `scripts/vlibc_contracts.py`, `check_vlibc_headers.sh`, `third_party/vlibc` | the pin move's Commit 4 (pin `3d992b4`) | this row's pin stands on it |
| `verifying.adoc` 2014 to 2030 | keep-written (its bullets) | this row owns item 6's bullet |
| record 0020's amendment; record 0011 items 2, 3, 4, 9 | keep-written (record 0084 marks what it replaces); MA (item 9) | amendments by item |
| `tests/scalar/negative/reject_constant_dropped_*`, `reject_mode_query_*` | keep-written | Step 0 decides which ties are left |
| M5a (`std::integral` by entity, through inline namespaces) | M5 | the libstdc++ goldens are its evidence for the name without one |

## 5. Ensemble (Fable twice a session at most, 1401)

- **orchestrator** (Opus xhigh): this plan; the briefings; the record, pages, status, handoff; every commit.
- **edg-backend-A** (Sonnet): bootstrap, CMake, the driver, the wrapper scripts, CI's script (T, W's driver side, C).
- **edg-backend-B** (Sonnet): `src/backend`, `two_readings.cpp`, `include/cerastes.h`, vlibc's change and
  `vlibc_contracts.py`, `check_vlibc_headers.sh` (P, W's back-end facts and texts, S, B).
- **test-mutator** (Sonnet): `run_tests.py` and its followers, the self-tests, every new test with its twin and
  mutants, `shim_fingerprint.py`, `stdlib_values.py`, the fixture compilers.
- **il-analyst** (Sonnet): Step 0's comparison, libstdc++'s macros for the counterparts, group H per library, the list
  of ABI switches, goldens against `--il_display`.
- **soundness-auditor** (Opus): each diff to `src/` before its commit, one round and a time-boxed re-read; Audits P,
  S and C on Fable. **advisor** (Fable): §2 before Commit R, once. **counsel** (Opus): the checkpoints before each commit,
  split point and close, and the Sonnets' questions.
- Disjoint files; each report also to `internal/pending/cxx-library/s<k>/<role>-report-<n>.md`.

## 6. Test budget

| Run | When | Size |
|---|---|---|
| Step 0: no-prover comparison, three scratch drivers | session 1 | about 24,000 driver runs, an hour at 4 workers; then the prover on at most 30 tests, twice |
| byte-identical regeneration against the base (`regen_vpr.py`, `vprdiff.py`) and the rejection texts | Commit 1; Commit 2 (C++ side) | the corpus |
| the comparison libc++ against libstdc++ on the built driver | Commit 3 | the C++ side, once |
| targeted: `tests/annotations tests/scalar tests/vlibc tests/il tests/edg-smoke` and the examples, both passes | Commits 3, 4, 6 | about 3,000 results |
| self-tests (`run_selftests.py`) | each commit that touches `scripts/` | the pool |
| `shim_fingerprint.py` (Commit 2 on) and `stdlib_values.py` (Commit 4 on) over every row of the table | each later commit | minutes |
| mutation tables of the new tests | the end of each part, a background lane | its own build directory |
| `scripts/check.sh`, full | once per session, after the last code change | joint where another session ends that day |

**macOS is seen only after a push.** The handoff asks the owner to push the branch after each of sessions 1 to 3 and
names what to read in the job (the one-row table; the forwarder and the fingerprint under Apple's libc++; the tied
tests; `libstdc++` refused and its goldens no orphans). A red macOS job is the next session's first part.

## 7. Questions, stop rules, acceptance, verification

- **Questions** to `counsel` first; one that blocks goes to the owner the moment it blocks (push, the question in
  text, a 15-minute timer, then the fail-closed answer, logged). Never the dialog.
- **Stops:** an `expect:` line, golden or self-test outcome outside §1; a header of the installed libraries that the
  front end no longer reads; a row on which the front end and a compiler differ over libstdc++, or an include form
  whose fingerprint differs (to the owner, with the program); a need for an EDG change, or for more in vlibc than
  2123's change; group H moving a name; a wrong
  program that verifies.
- **Acceptance.** Session 3: on Linux the program of 1615 is rejected and `r == 32` verifies, with "; built with
  libstdc++ 16"; `--stdlib=libc++` gives 24 and "libc++ 21"; `std::malloc` through `<cstdlib>` verifies under both;
  both passes and the full check are green. Session 4: `--compiler=g++-15` reads `/usr/include/c++/15` and says
  "libstdc++ 15"; the matching check line verifies and each wrong pair fails in cerastes and in the compilers.
- **Verification, end to end:** `build/cerastes verify tests/scalar/library_class_size_libstdcxx.cpp` (the line's
  ending); `build/cerastes verify --stdlib=libc++ tests/scalar/library_class_size_libcxx.cpp`; `python3
  scripts/run_tests.py tests/vlibc/malloc_cstdlib.cpp tests/il/g1`, then the same with `--stdlib=libc++`; `python3
  scripts/stdlib_values.py`; `scripts/build_docs.sh`; `scripts/check.sh`.

## 8. After approval: this planning session's close (documents only, on `cxx-library`; nothing pushed)

1. `git merge --ff-only m5b` (the pin move's Commits 3 and 4).
2. Save this plan as `.claude/plans/cxx-library.md`. Save to `internal/pending/cxx-library/planning/`: `README.md` (the
   facts with their numbers; "The last comparison"; "The forwarder under libc++"; what was tried and dropped), the
   three surveys and the cold reads, the spikes' scripts, lists and results (no binaries), `tools/`, and
   `handoff-passages.md`. **`internal/handoff.md` is not
   edited** (S15's session writes the joined one).
3. `internal/questions.md`: 2100 to 2124. `internal/notes/cxx-library.md`: what later sessions need.
   `internal/notes/side-sessions.md`: the row's section cut to a pointer. `internal/notes/m8.md`: rule 9's entries and
   group F's compiler part. `plan.md`: the "Any time" entry becomes "planned: 4 (likely 5), three before M5" with the
   order. `internal/status.md`: the entry, with the start-up reading.
4. The planning commit (no Claude trailer); the scratchpad's builds and binaries deleted; no process left (this
   workstation only; the old computer was looked at once, nothing was started there).
