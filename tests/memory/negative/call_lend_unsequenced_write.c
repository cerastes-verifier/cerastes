// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/call_lend_unsequenced.c
// Pins: record 0086 item 1, as built (question 2231): the callee keeps a share of the cell each of the two calls lends it: the caller that owns the cell writes it afterwards
#include <cerastes.h>
#include <stddef.h>

int keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int twice_read(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  int r = keep(p) == keep(p);
  int x = *p;
  return r + (x == 0);
}

int twice_owned(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  *p = 1;
  int r = keep(p) == keep(p);
  CERASTES_CHECK(*p == 1);
  *p = 2; // a share was kept
  return r;
}
