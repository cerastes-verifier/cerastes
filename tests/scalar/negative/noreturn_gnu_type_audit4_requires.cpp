// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8): the name in a requires-expression, without `decltype` (a requires-expression is not read).  An older rule refuses it first, so this pin holds with and without (8); when that rule is lifted (8) has to refuse it.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <cerastes.h>

__attribute__((noreturn)) void ex(int);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  static_assert(requires { &ex; });
  return 0;
}

int main() { return f(); }
