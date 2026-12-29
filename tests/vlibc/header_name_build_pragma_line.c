// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0083 item 10 (4), question 2156: a `#pragma` line above `#include <cerastes.h>` is no unfinished declaration.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
int helper(int x);
#pragma GCC diagnostic push
#pragma GCC diagnostic pop
#include <cerastes.h>
#include <stdlib.h>

int f(int x)
    CERASTES_REQUIRES(x == -1)
    CERASTES_ENSURES(r, r == 1)
{
  return abs(x);  // <- fails
}
