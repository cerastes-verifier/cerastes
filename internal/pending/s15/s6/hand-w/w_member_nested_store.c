#include <cerastes.h>
struct in { const int a[3]; int m; };
struct outer { struct in k; int n; };
int f(void)
{
  struct outer o = {{{1, 2, 3}, 0}, 0};
  struct in *c = &o.k;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &o.k && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&c->a[0] = i;
    i++;
  }
  return 0;
}
