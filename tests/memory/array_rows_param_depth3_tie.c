// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the tie of a contract read: with reads_range(a, n) in the requires and the ensures, a[1][1][2] != 0 in the requires makes the division by a[1][1][2] in the ensures safe (constant and symbolic cell); the cell is the same cell, so the check of the division holds
// Pre-registered from record 0064 item 7 and item 13 (Three dimensions: the tie of question 367 holds every index of the path, under reads_range and not under owns_range) and from audit round A3's measured output of w2/w2a_tie.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int ok_tie_reads([[maybe_unused]] int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][2] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[1][1][2]))
{
  (void)n;
  return 0;
}

int ok_tie_sym([[maybe_unused]] int a[][2][3], int n, [[maybe_unused]] int i, [[maybe_unused]] int j, [[maybe_unused]] int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3 && a[i][j][l] != 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r == 0 || r == 10 / a[i][j][l]))
{
  (void)n;
  return 0;
}
