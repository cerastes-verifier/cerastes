// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a declared-only function with its own `owns` and `reads` atoms beside the implicit atom of the `static` local
#include <cerastes.h>

void fill(int* p, const int* q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_reads(*q) && *p == *q);

int g(int x)
{
  static int n = 0;
  n = x;
  int y = 0;
  fill(&y, &x);
  CERASTES_CHECK(y == x);
  return n < y;
}
