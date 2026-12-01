// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the framing of a contract read a[e][e2][e3] by the range atom of its clause: the last cell of the last matrix, and cells of two ranges of different inner shapes (int a[][2][3] and int b[][3][2]) each in its own range
// Pre-registered from record 0064 item 7 (contract reads are framed by the atoms of the clause) and item 13 (Three dimensions) and from audit round A3's measured output of w1/w1c_frame.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int ok_frame_last([[maybe_unused]] int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && a[n - 1][1][2] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && a[n - 1][1][2] == 0)
{
  (void)n;
  return 0;
}

int ok_frame_other_shape([[maybe_unused]] int a[][2][3], int n, [[maybe_unused]] int b[][3][2], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0 && a[0][1][2] == 0 && b[0][2][1] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m))
{
  (void)n;
  (void)m;
  return 0;
}
