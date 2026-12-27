// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/range_least_matrix.c
// Pins: an element of the range is given away whole (`take`) before the lend, after a keeping call: the least share is nothing, so the lend fails at the call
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

// takes its cell whole and gives back the liveness cell only
void take(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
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
  take(&a[2][0][1]);
  int r = peek_mats(a, n); // <- here
  CERASTES_CHECK(r == a[0][0][0]);
  (void)r;
}
