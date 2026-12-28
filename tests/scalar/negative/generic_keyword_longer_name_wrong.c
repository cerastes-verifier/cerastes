// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/scalar/generic_keyword_longer_name.c
// Pins: record 0084 C6: the same with a claim that is false
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
  int my__generic = n < 100 ? n : 0;
  return my__generic;  // <- here
}
