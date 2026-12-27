// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: a lambda in a type that a `CERASTES_CHECK` only names (under `decltype`, under `typeof`) is refused: the contract's lambda is the quantifier's, not one that names a type
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  CERASTES_CHECK(sizeof(decltype([] {})) == 1);  // <- here
  CERASTES_CHECK(sizeof(__typeof__([] {})) == 1);  // <- here
  return n;
}
