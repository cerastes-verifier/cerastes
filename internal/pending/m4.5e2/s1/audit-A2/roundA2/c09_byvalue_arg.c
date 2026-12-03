#include <cerastes.h>
struct Q { int a[2]; int k; };
int use(struct Q q)
    CERASTES_ENSURES(r, r == q.a[1])
{
  return q.a[1];
}
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v + 1;
  return use(*(p - 1));
}
