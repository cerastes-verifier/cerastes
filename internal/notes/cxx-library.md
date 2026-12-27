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
