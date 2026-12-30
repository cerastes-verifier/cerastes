// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 (a cell site takes the cap too): a local array's range lent before a parameter's cell, held for writing and for reading
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>
static const int K[2] = {1, 2};

void range_then_cell(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p));

void range_then_read_cell(int *a, int n, const int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_reads(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n) && cerastes_reads(*p));

void owned(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  int a[2] = {0, 0};
  range_then_cell(a, 2, p);
  a[0] = 1;
}

void borrowed(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  int a[2] = {0, 0};
  range_then_read_cell(a, 2, p);
  a[0] = 1;
}
