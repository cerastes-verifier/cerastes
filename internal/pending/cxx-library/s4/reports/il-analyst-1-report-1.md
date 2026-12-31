# il-analyst-1, report 1: which names on a build's command line make it another C++ library
## Outcome
The list is measured. Recommended line (S/il-analyst-1/line.py, printed in line.log), 132/133 checks as wanted over 5 compiler
readers (-O0, -O2, gnu++20, c++23, c++17; after <cstddef> or <vector>); the cerastes front end (-std c++20 words of
`cerastes verify`) passes the default and refuses each name given by `#define N 1` before the include:
- libstdc++: `_GLIBCXX_USE_CXX11_ABI == 1`, U(_GLIBCXX_DEBUG), U(_GLIBCXX_DEBUG_PEDANTIC), U(_GLIBCXX_PARALLEL)
- libc++: `_LIBCPP_ABI_VERSION == 1` + U() of 27 names: every `_LIBCPP_ABI_*` whose -D changes the preprocessed text,
  and `_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR`; U(x) is `__builtin_strcmp(S(x), #x) == 0` (S expands).
- The one "not as wanted": `-D_LIBCPP_ABI_VERSION=2` passes because __config_site redefines it (/usr/lib/llvm-21/include/
  c++/v1/__config_site:12), so the -D has no effect here; the value form stays for another vendor's libc++.
## Method and numbers
1. cand.py: names in #if/#ifdef/#ifndef/#elif of the library's directories: 1330 (libstdc++16), 1183 (15), 524 (libc++21),
   union 1794; not unconditionally defined, or user-givable: 1038 / 923 / 493. I screened ALL tested names (superset).
2. screen.py: -D, -D=0, -D= (=1 is -D, checked), compared values, -U of predefines; preprocessed text of every standard header
   plus the ext/experimental headers that compile. Equal text = same program. prep.py: dedupe, compile check.
3. measure.py: stdlib_values.py's own rows (assert_unit/read_assertions), 47 mangled names, class layouts
   (g++ -fdump-lang-class, clang record layouts). 314 names measured (+86 compiler predefines).
## switches.tsv (379 rows, a name and library): 36 abi-switch, 8 user-option, 55 library-internal, 99 feature-test,
56 platform-or-system, 125 compiler-predefine (counts are rows, classes are my grouping by name, not measured).
Columns: changes, example, line form, default build, refused by line, in recommended line, public macros changed.
## Not in the recommended line, though a row, name or layout changes (the orchestrator decides; a line CAN see them)
- libc++ user options: REMOVE_TRANSITIVE_INCLUDES (rows); HARDENING_MODE, ENABLE_CXX17_REMOVED_*, ENABLE_EXPERIMENTAL (class layouts or set only)
- libstdc++/libc++ internals: _GLIBCXX_USE_CHAR8_T=0, _GLIBCXX_USE_POSIX_SEMAPHORE (15: binary_semaphore 4 -> 32),
  _GLIBCXX_NOTHROW=, _GLIBCXX_ABI_TAG_CXX11= (mangled ios_base::failure), _GLIBCXX_FILESYSTEM_IS_WINDOWS, _LIBCPP_WIN32API
- platform names (_WIN32, __arm__, __aarch64__, __OpenBSD__, __wasi__, _NEWLIB_VERSION, ENOTSUP, ...), feature-test
  (__cpp_lib_*, __glibcxx_*_traps), 33 compiler predefines (__SIZEOF_INT__, __cplusplus, __GNUC__, ...)
## No line can see
- `__need_wint_t` (libc++21): the spelled line passes with -D__need_wint_t (stddef.h consumes it); rows fail to compile.
- Any name given as itself (`-D_GLIBCXX_DEBUG=_GLIBCXX_DEBUG`, checked: passes), or #undef'd before the line (stated limits).
- Options with no macro: -fshort-enums (32-46 rows), -fpack-struct[=8] (240-3700 rows). Options apart: options.tsv.
## Set already by a default build (a line on them would refuse an ordinary build)
- _GLIBCXX_ASSERTIONS: set at -O0 by the library, not at -O2 (libstdc++ 15, 16); ext-only effect.
- cerastes front end: __EDG__, __clang__, _GLIBCXX_CLANG differ from g++'s; -std=c++23 sets __glibcxx_flat_map etc.
## Also
- cerastes-fe refuses `-D` of any reserved name ("is not supported: it is a reserved identifier"), so under `cerastes verify`
  these switches reach the line only through a `#define` in the source.
- Not seen by any probe but code differs (behaviour, or calling convention only): _GLIBCXX_DEBUG_PEDANTIC alone, the libc++
  ABI names *_TRIVIAL_ABI, FIX_*, *_REMOVE_NODE_POINTER_UB, STRING_OPTIMIZED_EXTERNAL_INSTANTIATION (all in the line).
- -m32 and -mx32 do not run (no 32-bit c++config.h); -ffreestanding is an #error with libstdc++.
- Limits: 89 names change only ext/experimental/pb_ds headers (not measured further); include guards excluded as switches;
  behaviour-only changes (function bodies) are outside (i)-(iii). No verifier runs; no repository file edited.
