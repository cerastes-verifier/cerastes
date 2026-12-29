// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8): the name directly under `sizeof`, without `decltype`; no older rule refuses it.  All builds agree on this program; the rule refuses every mention.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <cerastes.h>

__attribute__((noreturn)) void ex(int);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned long n = sizeof(&ex);
  return n == 0 ? 1 : 0;
}

int main() { return f(); }
