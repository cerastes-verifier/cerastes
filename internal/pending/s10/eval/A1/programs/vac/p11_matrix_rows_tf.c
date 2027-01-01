// H30 vacuity probe (gen.py): tf
#include <cerastes.h>
#include <stdlib.h>
int f(int *row, int n)
    CERASTES_REQUIRES(0 < n && n <= 3 && cerastes_owns_range(row, n))
    CERASTES_ENSURES(r, cerastes_owns_range(row, n))
{
  CERASTES_CHECK(1 == 1);
  row[n - 1] = 9;
  return row[0] > 0;
}
struct M { int g[2][3]; int tail; };
int main(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  struct M s = {{{1, 2, 3}, {4, 5, 6}}, 7};
  int r = f(m[1], 3);
  int r2 = f(&m[0][1], 2);
  int r3 = f(s.g[1], 3);
  int r4 = f(&s.tail, 1);
  int *e = m[0] + 3;
  r = (r > 0) + (r2 > 0) + (r3 > 0) + (r4 > 0) + (e > m[0]);
  CERASTES_CHECK(1 == 0);
  return r > 1000;
}
