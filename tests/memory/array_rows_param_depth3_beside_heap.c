// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a heap object beside a range over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x02_heap_beside.c, before this file's first run

#include <cerastes.h>
#include <stdlib.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int ok_heap(void)
    CERASTES_ENSURES(r, r == 7 || r == -1)
{
  int c[2][2][3] = {};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL)
  {
    return -1;
  }
  *p = 4;
  wm(c, 2);
  int r = c[0][1][2] + *p - 4;
  free(p);
  return r;
}
