// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_obj_local_loop_reads.c
// Pins: a callee keeps a share of the frozen local that the loop's pointer has moved onto: the iteration ends without what it began with
// Pre-registered from record 0078 item 2 and Audit L B1, before any run with its repair
#include <cerastes.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  int x = 1;
  const int k = 2;
  const int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    c = &k;
    keep(c);
  }  // <- here
  return *c;
}
