// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: each contract read of a cell of a range over matrices has its own ghost per index triple, so a divisor read in the postcondition is not safe by another cell's precondition
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe w1b_clause.c, before this file's first run

#include <cerastes.h>

int ok_same_cell([[maybe_unused]] int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][2] != 0 && 10 / a[1][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}
