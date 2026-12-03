#include <cerastes.h>
struct Q { int a[2]; int k; };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  *(v + 1) = v[0];
  return v[1].a[1];
}
int g(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  *(v + 1) = v[1];
  return v[1].a[1];
}
int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v + 1;
  *(p - 1) = p[-1];
  return v[0].a[1];
}
