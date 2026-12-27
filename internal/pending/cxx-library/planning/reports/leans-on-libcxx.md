# What leans on libc++ in cerastes (read-only; nothing run, built or changed)

Line numbers are LIVE's (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b`), and paths are relative to it. BASE is `.../worktrees/cxx-library`.

**BASE and LIVE.**
- These are the same in both: `config_macros.cpp`, `pp_events.cpp`, `include/cerastes.h`, `bootstrap.sh`, `ci-linux.sh`, `run_tests.py`.
- Only LIVE has: the library-size refusal, `kept_constant`, the evaluation-mode check, the type-builtin rule, and record 0020's 2026-12-26 amendment.

## Findings to read first

1. **libstdc++'s `<cstdlib>` looks as if it skips vlibc's shim.** I inferred this from the texts and did not run it.
   - The driver puts the shim directory before the platform's directories (`verify_main.cpp:562-573`).
   - libc++'s `<cstdlib>` does `#include <stdlib.h>` (llvm-21 `cstdlib:90`), which reaches the shim.
   - libstdc++'s does `#include_next <stdlib.h>` (`/usr/include/c++/15` and `16`, `cstdlib:83`), which searches only the later directories.
   - So a program that includes only `<cstdlib>` would get `malloc`, `free`, `exit` and `abort` without contracts. `installation.adoc:301-303` promises `std::malloc` "through the C++ headers too".
   - `<cstring>` is fine: line 48 is `#include <string.h>`. A plain `<stdlib.h>` still reaches the shim first, then libstdc++'s wrapper.
2. **On Linux the `native-ok` runs already build against libstdc++.** No harness command passes `-stdlib`, and record 0031:89 calls libstdc++ clang's default there. So C++ tests are verified over libc++ and compiled over libstdc++ today.
3. **The path rules look library-neutral.** I found no `c++/v1` or other library path in `src/`. `/usr/include` is already a system directory, so `/usr/include/c++/16` counts as system by path today.

## 1. Record 0011 item 4 (`internal/decisions/0011-verify-driver.md`)

| Lines | Rule | Verdict |
|---|---|---|
| 49-56 | System file: under the driver's own system directories "(the SDK, libc++, the clang resource directory)", by `realpath` | Neutral; only the wording names libc++ |
| 57-74 | `#line` and `GCC system_header` records refused, except in a system file by path | Neutral. libstdc++ writes `#pragma GCC system_header` about 300 times per version; exempt by path |
| 76-90 | `/usr/local/include` is a user directory | Neutral |
| 88-132 | No program macro inside a protected file; exempt in `#if`/`#elif`. `_LIBCPP_HARDENING_MODE` is only an example (106) | Neutral mechanism, libc++ example |
| 133-163 | Configuration macros. Group C (142-143): "cerastes reads libc++, a native g++ libstdc++". Group H (146-151): names differing because "cerastes reads ... in C++, libc++" | **libc++-specific reasoning**; group C already lists both libraries |
| 164-215 | Routes: direct read, tainted, formed, expansion record. A system file's own text is exempt (208-210) | Neutral; the tainted set follows the headers read |
| 220, 243-245 | Not listed: `_LIBCPP_HARDENING_MODE`, "about 364 `_LIBCPP_*`", "about 440 `_GLIBCXX_*`" | Covers both; the direction flips |
| 249-250 | Paste residual: "searched glibc, clang's headers, libc++ ... 10,501 `#if` lines" | Evidence is for libc++ |
| 263-299 | No program file read as a system file | Neutral |
| 322-366 | System files' `#if` lines read for constants, null characters, raw-string prefixes | Neutral; see the header check below |
| 369-374 | (e) to (e4), pragmas | Neutral |
| 375-436 | (f), pastes in conditions; examples are glibc and Apple | Neutral |
| 447-463 | (i), non-ASCII macro names: "No header of glibc, libc++, GCC or clang 21" | Neutral |
| 476-477 | (k) leans on no EDG diagnostic pragma in a system header | Neutral |
| 483-519 | Two readings are the same tokens | Neutral |
| 523 | A system function is used only through its contract | Neutral |
| 699-721 | Amendment: attributes, pragmas (e4), sixteen type builtins (C++ only) | Neutral; judged by position |

**Pragmas.**
- The closed list is record 0017:208-250, implemented by `pp_accepted_pragma` (`src/backend/pp_scan.cpp:622`). It covers verified files only, so it is neutral.
- 0017:94-95 says "neither the pinned SDK nor libc++ contains an EDG diagnostic pragma". My grep found none in libstdc++ 15 or 16.
- `_LIBCPP_PUSH_MACROS` is on no list. It is refused because its body reaches `_Pragma` (a closure over all macros). `internal/encoding.md:2846` names the libc++ macros caught.

**Pragma operator events** (record 0074:965-972).
- An event is accepted when every position lies in a platform system file. A `_Pragma` outside every macro is refused, in a system file too.
- 0074:972: "libc++'s own headers run `_Pragma` (2,126 runs of the corpus)". Neutral rule, libc++ evidence.
- In libstdc++ 15 and 16, `_Pragma` occurs only inside macros of `pstl/pstl_config.h:36,45,46`.

**My greps of the installed libstdc++ headers:** no null characters, no `u`/`U`/`u8` constants, 17-digit numbers or `R"` on `#if` lines, and no non-ASCII macro names. This does not show that EDG parses them.

## 2. Source code

**`src/backend/config_macros.cpp`**
- `:70-72`, `:102`: `_GLIBCXX_RELEASE`, `_LIBCPP_ABI_VERSION`, `_LIBCPP_VERSION`, `__GLIBCXX__` (group C). Neutral as a list.
- `:271`: `"cerastes reads libc++, and a build may read libstdc++"`. **Becomes false.**
- `:277-278`: "your build's compiler or C++ library brings its own headers (<float.h>, <tgmath.h>, libstdc++)". **Becomes wrong** for libstdc++.
- Group H was chosen by comparing cerastes over libc++ with native builds. The sources disagree on which library suppresses `isascii` and its kin: `internal/pending/m4.6/s10/667/il-analyst-667ev-report-2.md:44` says libstdc++, `config_read_cpp_isascii.cpp:4` says libc++. **Needs measuring again.**

**`src/backend/annotation_checks.cpp`**
- `:1983`: a comment naming `_PSTL_PRAGMA` and `_LIBCPP_PUSH_MACROS`. The targets are only `__COUNTER__` and `_Pragma` (`kPpTargets`).
- `:1891-1938`: a system header that undefines and restores a predefined macro is no change. Neutral.
- LIVE only: `kTypeTransformBuiltins`, sixteen EDG names. Neutral.

**`src/backend/pp_events.cpp`**: `file_class` (`:68`) sorts files into system, `<cerastes.h>`, vlibc and verified. No library names.

**`src/backend/encode.cpp`**
- **The size refusal (LIVE only).**
  - `library_class_in`, `:18593-18641`. The comment says "those of the library that the front end reads (libc++), while a build may link another".
  - `reject_library_size`, `:18643-18658`. Called from `reject_computed_sizeof_operand` (`:18664`) and `bound_form` (`:23152`).
  - Category `unsupported_expression`. Text: "the size" or "the alignment" + " of a class of the library (`X`): it depends on the C++ library that your build links".
  - Detection is by namespace, so it is neutral. The reason ends when the libraries agree.
- `in_std_namespace`, `:36854-36878`: walks to the outermost namespace and compares with `"std"`, so `std::__1` and `std::__cxx11` both match. Neutral.
- `reject_definition_in_std`, `:36880-36913`: names `std::move`, `forward`, `as_const`, `addressof`, `forward_like` in a comment only. Neutral.
- `constant_as_written` (`:51247`), `kept_constant` (`:51301`), LIVE only: use the front end's marks, no names. Neutral. The folded values come from the headers read.
- The `assert` matchers (`:46525-46700`) and the C-library name tables (`:36720-36790`) are about the C library.

**`src/driver/two_readings.cpp`** (LIVE only for this part)
- `is_mode_query`, `:702-712`: any identifier holding `constant_evaluated`, three `__builtin_` names, `consteval`, and `__is_valid_range`. **`__is_valid_range` is libc++'s own.** The substring also catches libstdc++'s `std::__is_constant_evaluated`.
- `split_pragma_operator` (`:802`) and `evaluation_mode_findings` (`:844`) exempt system files by path. Neutral.

**`src/driver/verify_main.cpp`**: the C++ directories are `CERASTES_TOOL_CXX_SYS_INCLUDES` (`:499`), one list fixed at configure time (`tool_paths.h.in:14`, `src/driver/CMakeLists.txt:23`). **This is the switch point.** `:513` passes the emulated clang version.

**`src/backend/verify_config.h`**: `system_dirs` and `library_dirs`; neutral. LIVE adds `constants_not_kept`.

**`src/driver/selftest.cpp`**
- `:1599`: `_LIBCPP_HARDENING_MODE` is not on the macro list.
- `:1619`: `_LIBCPP_VERSION` and `__GLIBCXX__` are on it.
- `:2943-2945` (LIVE only): rows for `__libcpp_is_constant_evaluated` and `__is_valid_range`.
- `:1356`: the exact success line.

## 3. Headers

- `include/cerastes.h`: includes nothing but `cerastes_run.h` (opt-in, `:57-58`). No `std::`, `_LIBCPP`, `__GLIBCXX__` or `__has_include`. **Neutral.** `cerastes_run.h` includes nothing either.
- vlibc has two headers, `include/vlibc/stdlib.h` and `string.h`:
  - Each does `#include_next` (`:17`, `:18`), then redeclares inside `extern "C"`.
  - The block exists because "libc++ 18 and 20 include <stdlib.h> from <math.h> inside an extern "C++" { }" (`stdlib.h:21-22`).
  - No `std::`. What leans on libc++ is reaching the shim (finding 1).
- Records that assume it: 0030:52-62 ("in C++ through libc++'s wrapper"), 0046:69 and 97-98, 0075:764.

## 4. Scripts

| Place | What it says |
|---|---|
| `scripts/bootstrap.sh:453-467` | Writes `build/tools/clang++-libc++`: `exec /usr/bin/clang++-21 -stdlib=libc++ "$@"`, and scrapes the C++ directories through it. **The root of the choice** |
| `scripts/bootstrap.sh:278-281` | Forces EDG's clang base: "no `__BYTE_ORDER__`, so libc++ stops" |
| `scripts/ci-linux.sh:85`, `:89-92` | Installs `libc++-N-dev` and `libc++abi-N-dev`, asserts their version equals clang's |
| `scripts/ci-linux.sh:154-157` | **Requires** `/usr/lib/llvm-N/include/c++/v1`; **fails** on `/c++/$GCC_MAJOR` or `include/c++/1[0-9]`: "the C++ include directories name libstdc++" |
| `scripts/test_run_tests.py:5915-5918`, `:5966-5969`, `:7982`, `:7993`, `:8012`, `:8017` | Pinned copy of those lines, with mutation cases ("libstdc++ allowed" must be caught) |
| `scripts/test_run_tests.py:20253-20255` | Needs an accepted `_Pragma` event from `<vector>`; "where a standard library runs none, this test says so". **Likely fails over libstdc++** |
| `scripts/test_run_tests.py:19845` | Defines libc++'s guard `_LIBCPP_STDLIB_H`; libstdc++'s is `_GLIBCXX_STDLIB_H` |
| `scripts/cpfe.sh:32`, `scripts/cerastes-fe.sh:33` | Use the same scraped list |
| `scripts/ci_toolchains.toml:18` | "clang-N and libc++ N on Linux" |
| `scripts/object_identity.py:588`, `:1094`; `test_object_identity.py:115-124` | About cerastes's own build; handle both libraries |

The scraped list in `build/env.sh` is `/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include`.

**Command lines**
- `native-ok` (`run_tests.py:2372-2381`): `<exe> -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I <include> -I <vlibc/include> [-isystem <fixture>] -c -o /dev/null <file>`. It runs for clang++-21 and for g++-16.
- `run_contracts.py:239-245`: `<g++> -std=c++26 -fcontracts <warnings> <opt> -DCERASTES_RUN_CONTRACTS=<n> -I <include> -I <vlibc/include> <src> -o <out>`. The compiler is `--cxx`, else `CERASTES_GCC_CXX`, else the highest `g++-N`; so libstdc++.

`check.sh`, `mutate.py` and `edg_tree.py` name no C++ library. `ci.sh` asserts no C++ library directory.

## 5. Annotated reading and source scan

- No exempt header and no exempt macro is listed by name. Exemption is by canonical path, or by macro invocation record.
- `_LIBCPP_HARDENING_MODE` passes because libc++ reads it only in `#if` lines, not because it is listed.

## 6. CI and pin records

- **0031-linux-ci.md**
  - `:19-20`: "EDG in Clang emulation over libstdc++ is a risk; libc++ is what macOS has".
  - `:31`: "The goldens name libc++'s inline namespace (`std::__1::integral`, 10 goldens), so libstdc++ would change them".
  - `:51-53`: directories "that name libc++ 21 and no libstdc++".
  - `:86-89`: "libstdc++ ... would rename them and is not needed by any test".
  - `:217`: CI covers "two builds of libc++".
- **0053-ci-toolchain-profiles.md**: `:62`, `:69` ("libc++ (and no libstdc++)"), `:83`, `:101-102`, `:114`, `:145`, `:161`, `:184-187`.
- **0001-toolchain-pins.md**: `:38` (packages `1:21.1.8-6ubuntu1`), `:87-88`, `:96-112` (libc++ headers EDG failed on at M0), `:207`. `0016-ci.md:158-162` says the same.
- **`.github/workflows/ci.yml`** names no C++ library.

## 7. User documentation and the success line

The line is built in `src/driver/pipeline.cpp:100-103`. A note is appended only for self-test hooks:

`<file>: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)`

- Consumers that match its text: `run_tests.py:1926` (accepts any text after "one translation unit: "), `selftest.cpp:1356`, `test_run_tests.py:14702` and `:15666`.
- It is quoted in `verifying.adoc:34`, `installation.adoc:248`, `memory.adoc:3232`, and throughout `tutorial/*.adoc`.

Sentences about the library:
- `verifying.adoc:1370`: the macros of a system header, "as those of libc++ do", are accepted.
- `verifying.adoc:1589-1590`: "cerastes reads libc++ (`_LIBCPP_VERSION`), and your build may read libstdc++".
- `verifying.adoc:1641-1643` and `:1670-1671`: the unlisted `_LIBCPP_*` names, and group C.
- `verifying.adoc:2018-2019` (LIVE only): "cerastes reads libc++, and your build may link libstdc++ ... 24 bytes in the one and 32 in the other".
- `installation.adoc:45`, `:50-52`, `:294-297`, `:309-313`; `dev/building.adoc:42-43`, `:75`; `dev/testing.adoc:260`; `README.md:36`.
- `ordinary-compilers.adoc:57-58`: the header "works with any standard library" (stays true).

No sentence tells the user to build with libc++.

## Tests that name libc++ (not a complete list of what would change)

- Ten goldens with `std::__1`, all under `tests/il/`: `verifast-plain/` (`integral`, `integral_wrong_spec`, `integral_per_instantiation`, `integral_fallback`), `contrast/not_integral`, `g1/check1` to `check4`, `inventory/ops`.
- `tests/annotations/`: `macro_channel_feature_libcxx.cpp` and `macro_channel_libcxx_nested_ok.cpp`. In `negative/`: `macro_channel_feature_libcxx_wrong`, `macro_channel_libcxx_code`, `macro_channel_libcxx_nested`, `config_read_cpp_libcpp_version`, `config_read_cpp_libcpp_clang_ver`, `config_read_cpp_isascii`, `pp_system_macro_libcxx`, `pp_lone_quote_relex`.
- `tests/vlibc/array_shim.cpp`, and `tests/edg-smoke/libcxx_headers.cpp` with its `_cerastes_fe` twin.
- LIVE only, in `tests/scalar/negative/`: `reject_mode_query_names.cpp` (`:34`, `:63` name libc++ internals) and `reject_library_class_sizeof_wrong.cpp`.
- Several LIVE `reject_constant_dropped_*` tests also mention a library; I did not read them.

## Ranking, hardest first (my judgement)

| # | Item | Why |
|---|---|---|
| 1 | EDG in clang mode reading libstdc++ | Unknown; 0031 calls it a risk |
| 2 | vlibc's shim and `<cstdlib>` | Contracts may be lost; needs a design |
| 3 | One include list fixed at configure time | Bootstrap, CMake, driver and wrapper scripts share it |
| 4 | Group H and the tainted set | Evidence must be measured per library |
| 5 | Goldens and libc++-named tests | Need a per-library form or a pinned library |
| 6 | `ci-linux.sh` assertions and their pinned copy | They forbid libstdc++ today |
| 7 | `__is_valid_range` | One name; look for libstdc++'s counterparts |
| 8 | Size refusal | Keep it until the match with the build is established |
| 9 | Messages, docs, success line | Text, but the line is pinned in many places |

## Looked for and not found

- Any `c++/v1`, `__1` or `__cxx11` test in `src/`.
- `initializer_list` or `type_info` recognised by name in the encoder, or `std::move` outside a comment.
- `-stdlib=` in any script but `bootstrap.sh`.
- Any check that the build's library matches the one cerastes read.
- Any statement in the success line about the library.
