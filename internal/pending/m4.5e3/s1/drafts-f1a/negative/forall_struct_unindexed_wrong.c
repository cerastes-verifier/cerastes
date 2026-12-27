// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/forall_struct_unindexed.c
// Pins: 0082 item 2 (F1a) twin: the function returns 0 without comparing, so the clause that says p[r].x is the largest x fails
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool le_at(int i, const struct P *p, int n, int r)
{
  return !(0 <= i && i < n) || p[i].x <= p[r].x;
}

int pick_max2(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)p;
  (void)n;
  return 0; // <- here
}
