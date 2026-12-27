// expect: rejected cerastes-unsupported_declaration @ L13
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: the type builtin formed by a paste is not a name of the file, and the bound under it is refused as any other (g++ 16 evaluates `n++` and `f(1)` returns 2; clang 21 returns 1)
#include <cerastes.h>

#define P(a, b) a##b

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]]
  int x = static_cast<P(__remove_, extent)(int[n++])>(3);  // <- here
  return n;
}
