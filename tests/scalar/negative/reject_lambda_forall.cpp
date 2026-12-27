// expect: rejected cerastes-unsupported_annotation @ L8
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: the lambda of `forall` in a contract keeps its own rules: one report, the quantifier's, and none for the lambda on the line below
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(
        n == 1 && cerastes::forall(  // <- here
            [](int i) { return i >= 0 || i < 0; }))
{
  return n;
}
