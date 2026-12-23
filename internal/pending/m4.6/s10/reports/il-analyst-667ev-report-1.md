# il-analyst-667ev report 1: system macros for the test-mutator's case E1 (question 667)

Date: see `date -u` at file mtime. Worktree m4.6 at 6e27aaf7; front end `$W/build/cerastes-fe` and `$W/build/cerastes` (tip; `$S/frozen/base/` was empty, so the tip's binaries, as the briefing allows). Everything under `$S/667/evidence/` (`E`).
Marks: [R] read in output produced this session (command named), [I] inferred.

## Outcome

Names for E1, all in glibc headers that every `#include <stdio.h>`/`<stdlib.h>`/`<string.h>` pulls in, same C and C++ [R: `E/taint.c23.ext.txt`, `E/taint.c++20.ext.txt`]:

1. **`__GNUC_PREREQ(maj, min)`** (`/usr/include/features.h:179`; body `((__GNUC__ << 16) + __GNUC_MINOR__ >= ((maj) << 16) + (min))`). Names `__GNUC__`, `__GNUC_MINOR__` (group D). Both are DEFINED under cerastes (4 and 2), so this is the "listed name, defined" case, but it is the one a program really writes, and the values differ. Best E1.
   Probe `E/probes/e1v.c`, `int p5 = __GNUC_PREREQ(5, 0);` expanded with `-E`: cerastes `((4 << 16) + 2 >= ((5) << 16) + (0))` (false); gcc-16 `((16 << 16) + 0 >= ...)` (true); clang-21 `((4 << 16) + 2 >= ...)` (false) [R: `E/probes/e1v.{cerastes,gcc-16,clang-21}.txt`].
2. **`__glibc_clang_prereq(maj, min)`** (`features.h:190`; names `__clang_major__`, `__clang_minor__`, group D, both defined under cerastes). `__glibc_clang_prereq(21, 0)`: cerastes `((21 << 16) + 1 >= ((21) << 16) + (0))` (true), gcc-16 `0`, clang-21 same as cerastes [R: `E/probes/e1v.*.txt`, `c22`].
3. **`__glibc_has_builtin(name)`** (`/usr/include/x86_64-linux-gnu/sys/cdefs.h:50`, body `__has_builtin (name)`; also `__glibc_has_attribute(attr)` :45 -> `__has_attribute`, `__glibc_has_extension(ext)` :55 -> `__has_extension`; group E). This is the one that names a listed name that is **not defined as an ordinary macro under cerastes** (`--list_macros` has no `__has_builtin`: [R] `E/out/e.c23.ext.txt` has the three `__glibc_has_*` lines at 449-451 but no `#define __has_builtin`; EDG makes `__has_*` special macros with invocation records). Values differ between compilers: `__glibc_has_builtin(__builtin_speculation_safe_value)` cerastes 0, gcc-16 1, clang-21 0; `__builtin_elementwise_abs` cerastes 1, gcc-16 0, clang-21 1; `__glibc_has_attribute(noreturn)` cerastes 1, gcc-16 202311 (`E/probes/e1w.*.txt`, `e1v.*.txt`).
4. **`__bos(ptr)`** (`sys/cdefs.h:157`, body `__builtin_object_size (ptr, __USE_FORTIFY_LEVEL > 1)`) and **`__glibc_objsize(o)`** (`:167`, `__bos (__o)`): names `__USE_FORTIFY_LEVEL` (group B; defined as 0 under cerastes, 3 under gcc-16 `-O2`). `__bos(0)` expands to `__builtin_object_size (0, 0 > 1)` cerastes / gcc-16 -O0, and `__builtin_object_size (0, 3 > 1)` under gcc-16 `-O2` [R: `E/probes/e1w.*.txt`, `g7`]. Rarely written by a program (reserved name).

**Truly undefined listed names** (`__OPTIMIZE__`, `_FORTIFY_SOURCE`, `__SSP_STRONG__`, `__PIC__`, `__GLIBCXX__`, `__EXCEPTIONS` in C, ...): **no macro defined under cerastes has any of them in its replacement list.** [R] `E/taint.py`/inline check over `E/out/e.{c23,c++20}.ext.txt` (5898 / 4336 macros, a superset header set): the only undefined listed names that appear in a body of a defined macro are `__has_attribute`, `__has_builtin`, `__has_extension` (the three `__glibc_has_*`) and, C++ only, `__is_identifier` (in `__has_keyword(__x)`, which is a group A-E name itself, defined by EDG's predefined file). The glibc/libc++ macros that name `__OPTIMIZE__`-class names are defined only inside the `#if` branches that cerastes does not take (for instance `printf(...)`, `sprintf(str, ...)`, `snprintf(...)` of `bits/stdio2.h:49,87,145` name `__USE_FORTIFY_LEVEL` and exist only natively under `-O1` and up with gcc: absent from cerastes's table). So for the E1 test: use 1 (`__GNUC_PREREQ`) as the main case, 3 (`__glibc_has_builtin`) if the test must show an undefined (non-macro-table) listed name reached through a system macro.

## The detector fact for E1 (D2, the records) [R]

`E/probes/e1.c` (includes `<features.h>`, `<sys/cdefs.h>`, then `#if __GNUC_PREREQ(5, 0)`, `#if __glibc_has_builtin(__builtin_expect)`, `#if __glibc_clang_prereq(22, 0)`, and `__bos(p)` in a function) through `build/cerastes-fe <print_edg_command c23 args, without -D__CERASTES__> --il_display`: invocation-record counts per macro name against the same file with only the two includes (`E/probes/e1base.c`):

| assoc_macro | with the uses | includes only | delta |
|---|---|---|---|
| `__GNUC_PREREQ` | 38 | 37 | +1 |
| `__GNUC__` | 40 | 39 | +1 (the child) |
| `__glibc_has_builtin` | 2 | 1 | +1 |
| `__has_builtin` | 2 | 1 | +1 (child) |
| `__glibc_clang_prereq` | 3 | 2 | +1 |
| `__USE_FORTIFY_LEVEL` | 4 | 3 | +1 (child of `__bos`) |
| `__bos` | 1 | 0 | +1 |

(`il_display` prints `start.seq`/`column` per record, not file and line: the lookup entries are not expanded, so I counted deltas rather than quoting positions; the root's own-ness is the orchestrator's `macro_channel.cpp` seq lookup.) So each invocation in own text leaves a root record of the system macro with a child record of the listed name, as design §2.1 says; the `__has_builtin` child exists although the table lacks the name.

Caveat on where the names come from: the listed-name set for these checks is the design's table A to E (design-667.md §1.4 lines 81-85), read as exact names; the record `internal/decisions/0011-verify-driver.md` had no "configuration macro" text yet when I looked (grep empty), so I did not check against it. The design's "88 names" counts 20+33+4+18+11 = **86** from its own table [R: `E/list_raw.txt`, counted by `E/mk_lists.py`]: two names of the 88 are not in the table text (ask the record's author which).

Processes started: none left (only front-end runs and `gcc-16`/`clang-21 -E`).
Next: the comparison tables (report 2).
