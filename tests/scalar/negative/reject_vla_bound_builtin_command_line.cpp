// expect: rejected cerastes-unsupported_declaration @ L11
// verify-options: -DRE=__remove_extent
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: the type builtin given on the command line stands in no file, and the bound under it is refused as any other (g++ 16 evaluates `n++` and `f(1)` returns 2; clang 21 returns 1)
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = static_cast<RE(int[n++])>(3);  // <- here
  return n;
}
