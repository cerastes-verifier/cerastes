// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, matrices: a range over matrices is lent after a callee kept part of one cell's share of matrix 1
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek_mats(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][0][0])
{
  (void)n;
  return a[0][0][0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 2)
{
  keep_slot(&a[1][1][2]);
  keep_slot(&a[1][1][2]);
  int r = peek_mats(a, n);
  CERASTES_CHECK(r == a[0][0][0]);
  (void)r;
}

void owned(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 2)
{
  keep_slot(&a[1][1][2]);
  keep_slot(&a[1][1][2]);
  int r = peek_mats(a, n);
  CERASTES_CHECK(r == a[0][0][0]);
  (void)r;
}
