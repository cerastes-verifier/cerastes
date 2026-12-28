// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/generic_keyword_longer_name.c
// Pins: record 0084 C6, question 2016: in C++ `__generic` is an ordinary (reserved) identifier and is refused all the same, by its exact name
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

int f(int n)
    CERASTES_ENSURES(r, r == n)
{
  int __generic = n;  // <- here
  return __generic;  // <- here
}
