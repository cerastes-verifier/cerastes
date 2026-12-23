// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_written_atoms.c
// Pins: record 0076 item 8: the written atoms of the declared-only function do not keep the exported function's `static` local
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
  CERASTES_CHECK(n == x);  // <- here
  return n < y;
}
