#include <cerastes.h>
struct Q { int a[2]; int k; };
struct R { struct Q q; int z; };
int f(void)
{
  struct Q v[3] = {{{1, 2}, 3}, {{4, 5}, 6}, {{7, 8}, 9}};
  struct Q *p = v;
  struct R w = {{{0, 0}, 0}, 0};
  w.q = *(p + 2);
  return w.q.a[1];
}
