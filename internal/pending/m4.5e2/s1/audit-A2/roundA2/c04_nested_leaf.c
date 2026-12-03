#include <cerastes.h>
struct Q { int a[2]; int k; };
struct R { struct Q q; int z; };
int f(void)
{
  struct R w[2] = {{{{1, 2}, 3}, 4}, {{{5, 6}, 7}, 8}};
  struct R *pr = w + 1;
  struct R t = *(pr - 1);
  return t.q.a[1];
}
