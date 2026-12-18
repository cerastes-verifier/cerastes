// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop that measures a literal: while ("Hello, world!"[n] != 0) n++; the invariant n <= 13 gives the bound row at the loop condition
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
size_t hello_length(void)
    CERASTES_ENSURES(r, r == 13)
{
  size_t n = 0;
  CERASTES_INVARIANT(n <= 13)
  CERASTES_DECREASES(13 - n)
  while ("Hello, world!"[n] != 0) {
    n++;
  }
  return n;
}
