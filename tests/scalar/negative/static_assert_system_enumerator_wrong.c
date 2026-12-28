// expect: error postcondition @ L15
// c-only: `_Static_assert` is C
// twin: tests/scalar/static_assert_system_enumerator.c
// Pins: record 0024 item 3: beside the skipped assertions the function is verified as written
#include <pthread.h>
#include <cerastes.h>

_Static_assert(PTHREAD_CREATE_JOINABLE == 0, "x");

int f(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x)
{
  _Static_assert(PTHREAD_CREATE_DETACHED == 1, "x");
  return x + 1;  // <- here
}
