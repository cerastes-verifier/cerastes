// expect: rejected cerastes-unsupported_declaration @ L10
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: a variable of such a type keeps one report, the statement's, though its bound stands on another line (the scope's dimension adds none)
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(0 < n && n < 10)
    CERASTES_ENSURES(r, r == n)
{
  [[maybe_unused]] int values  // <- here
      [
      n];
  return n;
}
