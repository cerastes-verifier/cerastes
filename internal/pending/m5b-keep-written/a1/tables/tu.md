# T-U: the five bugs on unmodified upstream main 6c9d69db9f (il-analyst, A0)

**All five reproduce** [run]. One limit: of 0038's two forms only the parameter crashes; the type-id form reads the type
as a routine without any visible symptom.

Build: edg-backend-A's `up` (S/tools/BUILDS.md: clang 21.1.8, linux-clang-debug, no ASan; `cpfe` and the
C++-generating `cpfe-cp`), on the old computer through `S/tools/rcpfe.sh`. Compilers on this workstation: g++-16/gcc-16
(16.0.1 20260322), clang-21/clang++-21 (21.1.8). Reproducers: `S/tables/tu/`. Commands below run in that directory
(`R=S/tools/rcpfe.sh`).

## 0035: a written expression is dropped (20f4cc541d)
- Reproducer `0035.cpp`: `enum { W = 2 * 8 };` at namespace scope, `constexpr int x = W + 1;` in a function.
  Control `0035-control.cpp`: the same with `enum { V = 5 };`.
- Command: `GEN=1 TOOL=cpfe-cp R up --c++20 $PWD/0035.cpp` (the C++-generating back end's output).
- Output: `constexpr int x = 17;` [run]. Control: `constexpr int x = ((V) + 1);` [run].
- Second observable, `TOOL=cpfe R up --c++20 $PWD/0035.cpp --il_display`: the initializer's `ck_integer` 17 (position
  3:21 to 3:25, kind `ck_integer`) has no `expr:` line [run].
- gcc 16 and clang 21 compile both files (`-std=c++20 -c`); they have no IL, so there is nothing to compare.
- Upstream by blame: the condition `!(in_file_scope(result_con) && mixed_regions_in_expr_tree(expr))`,
  `interpret.c` 36812 to 36813 at 6c9d69db9f, is `20f4cc541d2` (2026-09-02, "Address aborts uncovered by overnight
  testing") [read].

## 0036: `__builtin_memcmp` folds to the host's byte difference
- Reproducer `0036.cpp`: `constexpr int lt = __builtin_memcmp("a", "z", 1); constexpr int gt =
  __builtin_memcmp("\x80", "\x01", 1); static_assert(lt == -1); static_assert(gt == 1);`.
- Command: `TOOL=cpfe R up --c++20 $PWD/0036.cpp`.
- Output, rc 2 [run]: `error: static assertion failed with "lt" ... note: the final comparison was -25 == -1` and
  `... "gt" ... note: the final comparison was 127 == 1`.
- gcc 16 and clang 21: both accept the file (their values are -1 and 1) [run].

## 0037: `_Noreturn void f(void), g(void);` crashes
- Reproducer `0037.c` (one line). Control `0037-control.c`: two declarations.
- Command: `TOOL=cpfe R up --c23 $PWD/0037.c` and `--c11`.
- Output [run]: `Segmentation fault (core dumped)`, rc 139, both modes. Control: rc 0.
- gcc 16 (`-std=c2x`) and clang 21 (`-std=c23`): accept, rc 0 [run].

## 0038: `[[gnu::noreturn]]` on a parameter and in a type-id
- Reproducers `0038a.c`/`.cpp`: `int k([[gnu::noreturn]] int a);`; `0038b.c`/`.cpp`:
  `unsigned long n = sizeof(int * [[gnu::noreturn]]);`.
- Command: `TOOL=cpfe R up --c++20 $PWD/0038a.cpp` (and `--c23` on `.c`), the same for `0038b`.
- Output [run]: 0038a: `Segmentation fault (core dumped)`, rc 139, C and C++. 0038b: only
  `warning: attribute "gnu::noreturn" does not apply to non-function type "int *"`, rc 0, C and C++.
- 0038b reads memory it must not: under gdb on the PIN's stock `cpfe` (`S/pin/cpfe`; `apply_noreturn_attr` is
  byte-identical at 6c9d69db9f and at the pin [run: diff]), the function is entered with `entity_kind = iek_type` and
  `ap->family = af_std`, and reaches `rp->storage_class` with `rp` = the type [run]. So its bug file and test cannot rely
  on a crash for the type-id; the test records the diagnostic, and a sanitizer build would show the read.
- gcc 16 and clang 21 (C and C++): accept both with `-Wattributes`/`-Wignored-attributes` warnings, rc 0 [run].

## 0039: `using enum` with an attribute at class scope aborts
- Reproducer `0039.cpp`: `enum class E { a }; struct S { [[maybe_unused]] using enum E; };`. Controls: the same without
  the attribute (`0039-control.cpp`, rc 0), and the attribute at namespace scope (`0039-ns.cpp`, rc 0: silently
  accepted).
- Command: `TOOL=cpfe R up --c++20 $PWD/0039.cpp`.
- Output [run], rc 134: `internal error: assertion failed at: "class_decl.c", line 34352 in scan_class_definition`.
- gcc 16 rejects both attribute forms (`error: expected unqualified-id before 'using'`); clang 21 accepts both with
  `warning: ISO C++ does not allow an attribute list to appear here [-Wcxx-attribute-extension]` [run]. For the fix's
  severity: a diagnostic, not silence, at both scopes is what the two compilers do; they differ between error and warning.
