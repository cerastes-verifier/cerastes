#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[4]; int b; };
int f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(res, cerastes_owns(*s))
{
  int *r = s->a;
  int *t = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && r == s->a + i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    *r = i;
    *t = i;
    r++;
    i++;
  }
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
