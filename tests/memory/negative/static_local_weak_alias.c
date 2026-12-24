// expect: rejected cerastes-unsupported_declaration @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: `#pragma weak pub = count` gives the `static` function `count` the external name `pub`, under
// which the other file calls it back.  That file is `int pub(int); void tick(void) { pub(1); }`: the call sets `n` to 8 between
// the two lines of `count` around `tick`, and a binary built from the two files fails the check in C.  Every `#pragma weak` is
// refused, at the pragma.
#include <cerastes.h>

void tick(void)
    CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  tick();
  CERASTES_CHECK(n == 7);
  return n;
}
#pragma weak pub = count
int main(void)
{
  return count(0) == 7 ? 0 : 1;
}
