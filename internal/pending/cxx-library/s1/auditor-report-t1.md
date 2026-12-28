# Audit T1 (Opus): part T's driver side (saved by the orchestrator from the hand-back)

**Verdict, round T1 (snapshot a2e14581a4): APPROVE. Nothing blocks, and the default is the base.**
Strictly, the answer to the briefing's question is yes in two known classes: finding 1 (stated in 0083 item 7) and finding 2 (question 2129's class). In both, a wrong program verifies only because of the new option.

A = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/audit-t1 (programs `p/`, outputs `w/<program>.<row>/out`, fake toolchains `fake/`). `A/run1.sh <file> <row>` verifies through memrun; `A/nat.sh <file>` runs clang++-21 over libc++, 16 and 15, and g++-16 and g++-15.

## Findings

1. **Should fix before part W; unsound; known class (0083 item 7, m8.md, group F).** `__cpp_lib_modules` under the libstdc++ rows. `A/p/modules.cpp`: `#include <version>`, `#ifdef __cpp_lib_modules return 1; #else return 0;`, claim `r == 1`.
   - `--stdlib=libstdc++` and `libstdc++-15`: **verified**. All five builds return 0. The base and `--stdlib=libc++` refute it.
   - Cause: the front end predefines `__cpp_modules`, which no compiler here does. `/usr/include/c++/16/bits/version.h:2470` builds the name on it.
   - T makes this reachable by option; W makes it the Linux default. The briefing's accepted list does not name it.
   - Possible fix: list `__cpp_modules` and `__cpp_lib_modules` in group A of `config_macros.cpp`. That changes an outcome, so it is a question for you or the owner.
   - Same root, older, in main: `#ifdef __cpp_modules` with no header (`A/p/pmod.cpp`) verifies in the base and all five builds return 0. So does `_WCHAR_T` (`A/p/wchart.cpp`). Both fall under 0011's stated residuals.
   - g++ only: `__cpp_lib_is_pointer_interconvertible` (`A/p/ptrint.cpp`, claim 0) verifies under `libstdc++`. clang gives 0, g++ 16 and 15 give 1. Also stated.
2. **Note; unsound; 2129's class, closed by item 5 in session 2.** `-I` of another row's directory. `A/p/irow.cpp` (`<memory>`, `#ifdef INT_MAX`, claim 0) with `-I/usr/include/c++/15 --stdlib=libstdc++-16`: **verified**. g++-16 and clang++-21 with the same `-I` return 1. The rows give 2129 a new form.
3. **Note; fail closed today.** A file of another row (your point 4):
   - libc++'s `<cstddef>` under `libstdc++`, by absolute path or as `<c++/v1/cstddef>`: exit 2, cannot open `__config`. Those files are no longer system files there.
   - libstdc++ 15's file under any row stays a system file, because it lies below `/usr/include`. `<c++/15/cstddef>` under `libstdc++` (16) is accepted and verifies (`A/p/mixed.cpp`; I did not build it). 15's `<string_view>` under 16 or libc++ is refused by front-end errors.
   - Consequence for item 5: the path rule alone cannot tell row 15 from row 16. It must compare with the rows' own directories.
4. **Note; CI.** The two new asserts in `ci-linux.sh` fail where they must. I ran them on 9 values and with the variable unset. They check names only: a row `libstdc++-M` whose `_INCLUDES` or `_MAJOR` were another version's would pass. Bootstrap cannot produce that today. One more assert on `CERASTES_CXX_LIBRARY_LIBSTDCXX_<M>_INCLUDES` naming `/c++/M` would close it.
5. **Note; fail closed.** `bootstrap.sh:486` needs `tomllib` (Python 3.11). With an older `python3` on macOS, bootstrap would stop with a traceback and no `die` text. By reading; not run on macOS.
6. **Note.** `ninja` in `build/cmake` after a pull, without bootstrap, leaves the table empty. The target `cerastes` is then undefined and an old binary stays, with only a STATUS line. By reading. This mechanism is older, and `check.sh` goes through `bootstrap --build-only`.
7. **Note.** `--stdlib=` is user-visible and has no page yet (invariant 8, same milestone; planned for W).

## By the briefing's points

1. **System list: every user takes the chosen row.**
   - `build_edg_command` is the only source. Its list feeds the EDG command, `platform_include_options`, `system_directories` (so every `is_system_file` through the run's configuration) and the readings' command line.
   - Seen with strace under `libstdc++-15`: both readings, and both `--list` runs of the pragma gate, name only c++/15.
   - `verify` of libc++'s own `cstddef` is refused as a system file by default, and is not one under `libstdc++`.
   - `--cerastes_print_edg_command`: `c++20` and `c23` equal base-v1 (tree path apart). The rows equal Step 0's x-s16 and x-s15 commands, vlibc apart, so Step 0's front-end measurements should carry over.
   - No cached or C list is used for C++.
2. **Refusals: all exit 2.** 30 refused command lines: unknown word, empty, other case, leading or trailing blank, newline, `-14`, `-016`, `libc++-21`, a comma list, twice (same or different value), C by `.c` and by `--std=c23` in either order, `--stdlib` without `=`, `-stdlib=`. A `.c` file with `--std=c++20 --stdlib=libstdc++` is accepted and verifies. `cpfe.sh` and `cerastes-fe.sh` refuse the same kinds.
3. **Bootstrap.** I ran section 6a alone, lifted from the snapshot, with fake compilers. No fake gave a row whose directories or major belong to another library.
   - Selected GCC without headers, unmeasured major 17, ignored `--gcc-install-dir`, a compiler that always answers libc++, a `-dM` answer that disagrees with the list: the row is dropped with a warning each time.
   - Extra tail directory, `CPATH`, `C_INCLUDE_PATH`, `CPLUS_INCLUDE_PATH`: bootstrap stops.
   - A ci_toolchains file naming only 16: 15 gets no row, with a warning.
   - `env.sh` and the CMake cache agree with that run. The stale `CERASTES_CXX_SYS_INCLUDES` in the cache is unused.
4. and 5.: findings 3 and 4.

## Also reproduced

- `cerastes --selftest`: 1522 checks passed.
- Against the builds: `LC_ALL` behind `<string>`, `catalog = 3000000000`, `INT_MAX` behind `<memory>`, `EINTR` behind `<atomic>`: each libstdc++ row gives its own build's answer (15 and 16 differ as the compilers do). `sizeof(std::string)` as an index stays refused under both libraries.
- `std::abs` and `std::abort` after `<cstdlib>` under libstdc++: `call_without_contract` (fail closed, part P).
- `abs(long)`, `div` and the guards after 30 include forms with today's vlibc under `libstdc++`: equal to g++-16 in all I saw. `parallel/algorithm` gives no value in cerastes (no `omp.h`, as with clang).
- No inhale, assume or axiom added; `src/backend`, `src/vir` and `src/viper` are untouched in the snapshot.
- The must-verify and must-fail pair `stdlib_libstdcxx_off_type` is untracked in W, not in the snapshot. I read it and did not run it. It has to land with T.

## Not determined or not run

- macOS; the CI profiles; a real host with libstdc++ 14; `run_tests.py`; the harness changes and the newer `src/backend` edits now in W (outside the snapshot).
- Item 2's `libstdc++` on macOS: only through the self-test's fixed table.

I edited nothing in the repository. None of my processes are left running.

