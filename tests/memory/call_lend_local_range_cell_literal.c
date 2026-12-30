// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 in a function that holds a string literal (question 2234): the cap stays at a site that takes the place's own amount
// Pre-registered from record 0086 items 3 and 4 as amended by question 2234 (S19 Part A), before the run of its binary
#include <cerastes.h>
#include <stddef.h>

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
  (void)"x"[0];
  int a[2] = {0, 0};
  range_then_cell(a, 2, p);
  a[0] = 1;
}

void borrowed(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)"x"[0];
  int a[2] = {0, 0};
  range_then_read_cell(a, 2, p);
  a[0] = 1;
}
