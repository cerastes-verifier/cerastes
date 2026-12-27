// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 238 (0060 item 6, amended by record 0081): keep_slot keeps a fraction of slot 1 and gives the liveness cell back, twice; the range is then lent at the least share it holds anywhere, so the call passes
// Was tests/memory/negative/range_call_reads_unequal_pin.c (M4.5e1f flip F1)
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void pinned(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek(p, n);
}
