// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 238, the two-atom form (record 0081 item 3): after keep_slot(&p[1]) the range is passed twice to a callee that reads both; the amounts are halves of the least share, so the sum-form marked rows hold
// Was tests/memory/negative/range_call_reads_two_atoms_pin.c (M4.5e1f flip F2); its twin is F3's file
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek2(const int *p, int n, const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, m))
{
  (void)p;
  (void)q;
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

void f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1]);
  peek2(p, n, p, n);
}
