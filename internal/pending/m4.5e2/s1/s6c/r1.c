#include <cerastes.h>

int ignore(int m[][3])
{
  return 0;
}

int whole(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n))
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return ignore(m);
}

int init_local(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  int (*r)[3] = &m[1];
  return r[0][0];
}

int cmp_eq(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return &m[1] == &m[2];
}

int call_arg(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return ignore(&m[1]);
}
