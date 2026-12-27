# Second cold read: the repaired plan

Rule 4 is still blocking: under libstdc++ the forwarder gives cerastes more global overloads than the build has. I could not run the driver, so the cerastes side is traced from the header texts; the compiler side is measured.

## 1. Still blocking: rule 4

**The forwarder reads libstdc++'s `stdlib.h` wrapper where an ordinary build does not.**
- **Route:** `<cstdlib>` → forwarder → `#include_next <cstdlib>` (glibc, `std::` names) → `#include <stdlib.h>` → shim → `#include_next` → `/usr/include/c++/16/stdlib.h` 33 to 84. That block declares `using std::abs;` and `using std::div;` at global scope.
- **Measured on the build's side:** after `#include <cstdlib>`, `<string>` or `<algorithm>` on standard input (`-dM -E`; g++-15, g++-16, clang++-21), `_GLIBCXX_CSTDLIB` and `_STDLIB_H` are defined and `_GLIBCXX_STDLIB_H` is not. The build never reads that block.
- **Consequence:** in cerastes the global `abs` has the `long`, `long long` and floating overloads, and `div` its `long` ones. In the build `::abs` is glibc's `int abs(int)` alone.
- **Candidate wrong program:** `#include <cstdlib>`, `<cerastes.h>`, and `int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(abs(1L)); }`. Cerastes would give 8; g++ and clang give 4.
- **Why it is likely accepted:** keep-written's C4 takes a call in a `sizeof` operand as it is taken outside a bound, and its plan lists "`sizeof` of a call" as coming back.
- **Why your probe missed it:** `S/s3/p/b2_cstdlib.cpp` asserts `sizeof(std::abs(1L))`, the qualified name, which holds in both worlds.
- **What fails closed:** an evaluated `abs(v)` with a `long` resolves to the library's inline overload, which has no contract. A program's own `long abs(long)` clashes with the using-declaration (a false refusal).
- **Same route, to probe:** `#ifdef _GLIBCXX_STDLIB_H` after `<cstdlib>` is true in cerastes and false in the build; the name is not in `config_macros.cpp`.

**Repair.** No forwarder that reaches the contracts through `<stdlib.h>` avoids this. I see two forms:
- **In vlibc, two edits:** the shim's `#include_next` moves outside its guard, and the forwarder brackets its `#include <stdlib.h>` with libstdc++'s own `_GLIBCXX_INCLUDE_NEXT_C_HEADERS`. Traced on paper, every route then equals the build plus the contracts. It breaks 2116 and changes what the guard test reads, so it needs its own comparison.
- **In cerastes:** refuse what the wrapper adds when the program did not include `<stdlib.h>`. This is wider and harder to state.

At the least, Step 0 gets the unqualified probe as a stop, and rule 4 states the property: after any route, the global namespace is the build's plus the contract redeclarations.

**Traced and sound**, against a compiler with only `-I <vlibc>/include`:
- **`<stdlib.h>` and `<vlibc/stdlib.h>`:** the same overload set; glibc's declaration is first.
- **Recursion:** the three guards terminate.
- **`<cmath>`:** as rule 4 states (only `_STDLIB_H` is defined).
- **Predefined guards:**
  - `VLIBC_CSTDLIB`: the library's `<cstdlib>` is never read; errors.
  - `VLIBC_STDLIB_H`: as today.
  - `_GLIBCXX_CSTDLIB`: errors in the wrapper.
  - `_GLIBCXX_STDLIB_H` with `<stdlib.h>`: vlibc's declarations come first, as the libc++ self-test pins today.
- **`extern "C++"`:** no new block.
- **libc++ 21, and Apple's by reading:** `cstdlib` 90 says `#include <stdlib.h>`, so the forwarder adds a file and no token. `S/s3/g3/results-c3f-v1.tsv` has 0 of 2,083 rows differing.

**2116 against vlibc's own rules.**
- `/home/matt/Documents/cerastes/vlibc/CLAUDE.md` 102 says the directory "holds only headers named after C standard headers".
- Its `test/CMakeLists.txt` 47 globs `*.h`, so the forwarder would have no vlibc test.
- "Exactly 2121's file" then stops the session at first contact. Allow the sentence and a test row.

**Cerastes's side of the forwarder.**
- `scripts/check_vlibc_headers.sh` also globs `"$shim"/*.h`. The forwarder is never read as a non-system file (0046 item 3) and must be C++ only there. The script is not in Commit 2's list.
- No test pins the new guard (`#define VLIBC_CSTDLIB` before `<cstdlib>`).

## 2. New problems from the repairs

**Rule 6's `#error` cannot be written as stated.**
- A header cannot know at inclusion that a check macro will be used later. A `#error` in `<cerastes.h>` would stop every `-D_GLIBCXX_DEBUG` build that includes it, which is not opt-in.
- "The command line has defined" is not observable for two of the listed names. Measured: with nothing included, none is defined. After `<version>`, libstdc++ itself defines `_GLIBCXX_USE_CXX11_ABI 1` (`c++config.h` 370 to 371) and libc++ `_LIBCPP_ABI_VERSION 1`. `#ifdef` then fires in every build that included a library header first.
- **Smallest sound form:** put the test in the check macro's own `static_assert`, so it exists only where the line is written, after the includes, for cerastes and compilers alike.
  - Value tests for the always-defined names: `_GLIBCXX_USE_CXX11_ABI == 1`, `_LIBCPP_ABI_VERSION == 1`. A library configured with the old ABI as default then fails the line in cerastes too; state it.
  - For names undefined by default (`_GLIBCXX_DEBUG`, `_GLIBCXX_PARALLEL`): compare the stringified expansion with the stringified name, since an undefined macro expands to itself.
- `_LIBCPP_ABI_VERSION` is on the configuration list (`config_macros.cpp` 71, group C), so the exemption must name it beside the version macro.

**The second pass against the harness as it is.**
- **Selection order.** `find_orphan_goldens` and the twin scan run on the selected headers (`scripts/run_tests.py` 3742 to 3753). If the pass filters at discovery, every golden of an unselected test is an orphan. Filter where the platform skip stands (about 3815), after those checks. Define the outcome when a named path has no selected test; today that is exit status 2.
- **CI parts.** The full check runs as `static`, `tests-K-of-N` and `long` through `scripts/check_parts.py`, and its `verify` proves every test is in one part. "After the tests stage" needs a part there and rows in `test_check_parts.py`. Neither file is named.
- **`--vpr-dir`.** It must be a directory named `vpr` under `build/` and not `build/check-alone/vpr`, which keep-going uses. The lint reads only `build/vpr/MANIFEST`, so the pass's Viper is not linted; say so. Keep-going's time-limit report has no path for the pass.
- **Native-ok policy.** A positive test that includes `<cerastes.h>` must carry `native-ok` (926 to 929). Commit 6's check-line test "tied to a version, no `native-ok` line" is a header error unless the policy gains an exemption.
- **Ties.** `VERIFY_OPTIONS_ALLOWED` is a tuple of exact strings; `--stdlib=libstdc++-<N>` needs a pattern. The harness needs the installed rows (a `build/env.sh` variable) to skip by name.
- **macOS.** The pass equals the first one there; `check.sh` should not call it.

## 3. Counts and citations

- **Fact 4, "rotating profiles give 15 or 16":** `ubuntu-24.04` (rotating, clang 20, gcc 14) and `ubuntu-24.04-clang18` (dispatch) presumably give libstdc++ 14, since Ubuntu 24.04 ships no newer GCC; I did not check the image. No libstdc++ 14 is installed here; it is unmeasured.
- **Fact 5, "each with the forwarder … with the prover 10 fail":** the prover logs (`S/s3/h3`, 19:51) predate the forwarder (20:26). With the forwarder only the no-prover rows exist: the same 24 differ, and 2,083 of 7,942 were done at my read.
- **Rule 4, "four lines":** the tried file has five directive lines.
- **Rule 3 now fits all four answers.** `stdarg.h` is only in the two GCC resource directories and clang's; no library directory or C directory holds it.
- **Citations that are right:** 0046 items 2 and 3; self-test lines 19845 and 20240; 5915 to 5969. The self-test of `vlibc_contracts.py` uses `notes.txt`, `array` and `stdlib.hpp` (631), so admitting `cstdlib` flips no row.

## 4. Does §1 list every expectation that moves?

With the order unchanged, yes as far as measured:
- The guard test is `same` under both libraries with the forwarder (row 1395 of both `g3` files).
- The six `<cstdlib>` tests are `same`.
- libc++ shows no difference.

Missing from §1:
- the outcome of §1's probe, if it verifies;
- the policy change that Commit 6's test without `native-ok` needs;
- the libstdc++ counterpart of the guard self-test should say exit status 2 with the library's errors, which no `expect:` line can pin.

### Critical Files for Implementation
- /tmp/claude-1000/s/094487129815/scratchpad/vlibc-f2/include/vlibc/cstdlib
- /home/matt/Documents/cerastes/vlibc/include/vlibc/stdlib.h
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts/run_tests.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts/check_parts.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/include/cerastes.h
