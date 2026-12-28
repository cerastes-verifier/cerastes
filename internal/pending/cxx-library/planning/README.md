# The planning of the C++ library row (2026-12-26): what was measured, and where it is

Plan: `.claude/plans/cxx-library.md`. Questions 2100 to 2124 (`internal/questions.md`). Everything here was made in
the planning session's scratchpad by spikes that the owner approved (2100: "All three here, 2 runs"); no file under
`src/`, `tests/` or `scripts/` of the repository was changed. The scripts hard-code the scratchpad's paths: **copy and
re-point, never run as they are.**

## Trees and drivers

- `tree`: the m5b worktree as it stood on 2026-12-27 00:03Z (Commit 3 before its last increment); `tree3`: `git
  archive` of `9ee8ac2ba2` (Commit 3 as committed), vlibc at `3e4d20f8`, EDG at `9a224d16f2` (the m5b worktree's
  checkout and its stock build's generated headers, read only).
- Drivers: one CMake build per tree and vlibc, configured again with other `-DCERASTES_CXX_SYS_INCLUDES=`
  (`tools/conf.sh` for `tree`, `conf3.sh` for `tree3`, `conf3h.sh` with the exact vlibc): `v1` libc++ 21 (`/usr/lib/llvm-21/include/c++/v1`), `s16` and `s15` libstdc++ (`/usr/include/c++/N`,
  `/usr/include/x86_64-linux-gnu/c++/N`, `/usr/include/c++/N/backward`), each followed by clang's own directory and the C
  directories: exactly what EDG's scrape tool prints for `clang++-21` (plain, and with `--gcc-install-dir=` for 15).
- vlibc: `tools/vlibc-exact/` holds the three files of the design as approved (2123): `cstdlib`, and `stdlib.h` and
  `string.h` with `#include_next` before their guard (made from the pin `3e4d20f8`; the row starts from `3d992b4`, so
  apply the change, do not copy the files). `tools/tried/`: the plain forwarder and the driver's order spike.
  `tools/vlibc_contracts-spike.diff`: the one line that lets the configure step accept the name `cstdlib`.

## 1. The front end over libstdc++ (`s1/`)

`sweep.sh`: one translation unit per top-level standard header, the driver's own EDG options, vlibc left out.
`results.tsv` (config, header, exit status, errors, warnings): libstdc++ 16 117 of 117 clean; libstdc++ 15 111 clean,
6 not shipped (`contracts`, `debugging`, `inplace_vector`, `mdspan`, `meta`, `simd`); libc++ 21 107 clean, 10 not
shipped. No warning anywhere. `tests/edg-smoke/libcxx_headers.cpp` (29 headers): stock `cpfe` and `cerastes-fe` exit 0
over libstdc++ 16 and 15. GNU emulation is refused by the front end's own options (decision 0007), so libstdc++ is read
in clang emulation, as `clang++` reads it. **libstdc++ 14 and older: not measured** (not installed; 2124).

## 2. Values (`s2/`)

- `values.cpp`: 598 values printed by a program (sizes and alignments, values and enumerators, `noexcept` answers,
  type identities). `values.<compiler>.out` for `clang++-21 -stdlib=libc++`, `clang++-21` (libstdc++ 16), `clang++-21
  --gcc-install-dir=.../15`, `g++-16`, `g++-15`. **79 lines differ between libc++ and libstdc++ 16**
  (`diff-v1-s16.txt`); **0** between libstdc++ 16 and 15; **0** between clang and g++ over 16, and over 15.
- `tools/asserts.py` makes `asserts.<lib>.cpp`: the same values as static assertions, read by the compilers
  (`nat.*.log`) and by the front end (`asserts.<lib>.log`). Three rows (R184, R185, R188: `compare`) fail in every
  reader over libstdc++, because the program printed a run-time value (2) and the assertion is evaluated at compile
  time (1). Over libstdc++ 16 and 15 the front end fails those three and no other: **it gives every row the verdict of
  clang and g++.** Over libc++ the front end fails none and clang fails the three: the front end folds `compare` to 2
  there (`cmp.cpp`: `__builtin_memcmp("c", "a", 1)` is 2 for the front end and 1 for both compilers).
- `macros.tar.xz`: the macro sets after the probe's includes (`macros-all.cpp`; `-dM -E`; the front end's
  `--list_macros`), compared by `macros-cmp.py`. `__cpp_lib_*`: libc++ against libstdc++ 16: 11 names only in libstdc++, 3 other values; 16 against 15: 3
  names, 1 value; clang against g++ over 16: 2 names only for g++; the front end against clang over 16 or 15: 1 name
  only for the front end (`__cpp_lib_modules`), over libc++ none. Public names: 15 brings 457 that 16 does not.
- `abi.cpp`: `-D_GLIBCXX_DEBUG`: `std::vector<int>` 56 for 24, `std::map<int,int>` 72 for 48;
  `-D_GLIBCXX_USE_CXX11_ABI=0`: `std::string` 8 for 32 (g++ 16); libc++'s hardening and ABI-version macros: no size
  among the three changed.
- From the pin move's re-read R7 (`from-m5b/enums.py`; its programs: `internal/pending/m5b/p1/probes/k33.cpp`,
  `catalog_type.cpp`): 5 of 78 library enumerations and member types differ in size (1617).

## 3. The tests (`s3/`)

`tools/diff_run*.py`: every C++-mode test that `run_tests.py` would run through `cerastes verify` and that includes
anything (7,942: 435 `.cpp`, 7,507 `.c` read as C++), with the `silicon_timeout` hook (no prover), under two or three
drivers; exit status, diagnostics (library and vlibc paths normalized), Viper and map compared. Each run is kept as
`s3/runs/<run>.txt` (the counts and every row that differs); the last one also in full (`*.tsv.xz`: test, kind, exit
status under the base and under the other, what differs, seconds). `prover-<run>-<library>.txt`: `run_tests.py`'s log.

### The last comparison (`h3w-*`, `prover-hh-*`): the design as approved

Base: libc++ as today (`c3-v1`). Against it, with the exact forwarder (`vlibc-exact`), the search order unchanged:
- **libc++** (`c3h-v1`): 7,941 identical; 1 differs, the guard test
  (`tests/vlibc/negative/reject_guard_defined_before_stdlib.c`: in C++ the front end's warning at L10; 2120).
- **libstdc++ 16** (`c3h-s16`): 7,917 identical; 25 differ: 24 `.cpp` and the guard test. No other `.c` test differs.
- With the prover on those 25: under libc++ 39 results pass and 1 fails (the guard test's C++ run, by the
  warning); under libstdc++ 16, 29 pass and 11 fail: the ten of the plan's §1 (seven test libc++'s own macros and
  names, three rest on a value) and the guard test's C++ run.

### Earlier runs, kept for their findings

- `d16` (snapshot, today's vlibc, shim first; stopped at 3,841 rows): 30 `.cpp` differ, six of them the `<cstdlib>`
  tests (`call_without_contract` under libstdc++); 3,406 `.c` identical. `prover-h-*`: the prover on the 30.
- `c3`, `f3-*`, `prover-h3-*` (the shim after the library's directories, withdrawn): the six tests pass, the guard
  test breaks; with the prover 10 of the 24 fail under libstdc++, none under libc++.
- `g3-*` (the plain forwarder, withdrawn; stopped at about 2,100 rows): nothing differs under libc++.
- Goldens (outputs not kept; `cerastes-fe --cerastes_walk` with the library's directories): the ten under `tests/il/`
  that name `std::__1::integral` equal their goldens under libc++ and differ under libstdc++ 16 and 15 only by `std::`
  for `std::__1::` (45 lines); 16 and 15 give the same bytes.

### The global namespace (`fp/`)

`run.py`, `results.txt`: bits for "`abs(1L)` is a `long`" (1), "`div(1L, 1L)` is an `ldiv_t`" (2), "`abs(1LL)` is a `long long`"
(64) and the guards `_GLIBCXX_STDLIB_H` (4), `_GLIBCXX_CSTDLIB` (8), `_STDLIB_H` (16), `_LIBCPP_STDLIB_H` (32), read
from the error on `char (*fp)[F + 1] = 1;`, after 13 include forms, in g++ 16, clang 21 (only `-I <vlibc>/include`)
and the scratch drivers.

| Form | compilers, libstdc++ 16 | today's vlibc | plain forwarder | exact forwarder | all three, libc++ |
|---|---|---|---|---|---|
| `<cstdlib>` | 24 | 24 | **95** | 24 | 115 |
| `<stdlib.h>`; `<vlibc/stdlib.h>`; the four pairs | 95 | 95 | 95 | 95 | 115 |
| `<string>`; `<algorithm>`; `<cmath>` then `<cstdlib>` | 24 | 24 | **95** | 24 | 115 |
| `<cmath>` | 16 | 16 | 16 | 16 | 0 |
| `<cstring>` | 0 | 0 | 0 | 0 | 0 |
| `<array>` | 0 | 0 | 0 | 0 | 115 |

Under libc++ clang, today's driver and the exact forwarder give the same number in every form.

### Probes (`p/`)

`m01.cpp`, `m02.cpp` (a library macro read in `#if`: verified with libc++'s branch, the binaries take the other);
`b2_*.cpp` (`abs(long)` after each include form: missing after `<vlibc/stdlib.h>` when the shim stands after the
library); `b3_*.cpp` (the unqualified `abs(1L)` and `_GLIBCXX_STDLIB_H` after `<cstdlib>` alone: the plain forwarder's
fault); `bw_*.cpp`, `bx_*.cpp` (the build's check, with a scratch `<cerastes.h>`: `tools/cerastes-h-spike.diff`).

## What was tried and dropped

- **The shim after the C++ library's directories** (2107, void): `<vlibc/stdlib.h>` then passes the library's own
  wrapper by (`b2_vlibc.cpp`), and a program that defines vlibc's guard cuts glibc's header off in C++.
- **A plain forwarding `<cstdlib>`** (2121): reads libstdc++'s wrapper for a program that wrote only `<cstdlib>`.
- **The shim forwarding before its guard, without a forwarder:** does nothing for `<cstdlib>` with the shim first.
- **One macro that pastes the library's name** (`CERASTES_BUILT_WITH(libstdcxx, 16)`): `config_macro_read`, "can be
  formed here by token pasting". Two macros instead (2111).
- **A slip of the planning:** the stock front end, run from the worktree's root for the smoke test, wrote
  `hello.int.c`, `libcxx_headers.int.c` and `libcxx_headers.ti` there; removed within the hour. Run `cpfe` with a
  working directory of its own.

## Surveys and cold reads (`reports/`)

`leans-on-libcxx.md`, `tests-survey.md`, `neighbours.md` (three read-only surveys of the base and of the m5b worktree,
made before Commit 3 was committed: line numbers are that worktree's); `cold-read-1.md` (the shim's place is unsound;
ten should-fix items), `cold-read-2.md` (the plain forwarder is not exact; the second pass against the harness).
