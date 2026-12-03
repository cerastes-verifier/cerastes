// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: m[i] + j and m + i of a row parameter, &*(p + i) (folded to p + i in C, &*e in C++), p + i, i + p and p + n on a pointer parameter under owns_range(p, n): the null, liveness and bound rows pass, one past the end is formed and never read
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

int third(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  return *(p + 2);
}

int commuted(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return *(i + p);
}

int one_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  [[maybe_unused]] int *e = p + n;
  return p[0];
}

int row_elem(int m[][3], int n, int i, int j)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n && 0 <= j && j < 3)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n) && r == m[i][j])
{
  (void)n;
  return *(m[i] + j);
}

int row_step(int m[][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n) && r == m[i][0])
{
  (void)n;
  return (*(m + i))[0];
}

int addr_of_deref(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  int *e = &*(p + i);
  return *e;
}
