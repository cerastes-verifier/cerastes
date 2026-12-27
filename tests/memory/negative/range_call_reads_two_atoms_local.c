// expect: error lifetime @ L30
// mode: c23, c++20
// twin: tests/memory/range_call_reads_twice_after_keep.c
// Pins: question 238's two-atom form on a local array (record 0081, M4.5e1f flip F3): keep_slot(&a[1]) keeps a fraction of a[1] and pins the array; peek2(a, 2, a, 2) now passes at the least share, and the kept fraction is the real error: lifetime at `return 0;`, the array's scope exit
// Pre-registered from record 0060 items 6 and 8 (audit round 3) and, for the flip, from the M4.5e1f plan section 2 (record 0081), before the code
#include <cerastes.h>
#include <stddef.h>

int peek2(const int *p, int n, const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, m))
{
  (void)n;
  (void)m;
  return 0;
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int main(void)
{
  int a[2] = {1, 2};
  keep_slot(&a[1]);
  peek2(a, 2, a, 2);
  return 0;
}
