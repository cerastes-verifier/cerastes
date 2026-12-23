// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_written_load.c
// Pins: record 0076 item 8: beside a written `owns` through a load, the `static` local is still unknown after the call
#include <cerastes.h>

void bump(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp));

int g(int x)
{
  static int n = 0;
  n = x;
  int y = 0;
  int* q = &y;
  bump(&q);
  CERASTES_CHECK(n == x);  // <- here
  return n < *q;
}
