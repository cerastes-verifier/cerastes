#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[4]; int b; };
int f(struct S *s, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  s->a[0] = 1; s->a[1] = 1; s->a[2] = 1; s->a[3] = 1; s->b = 1;
  int *r = &s->a[1];
  int *t = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    *t = 9;
    s->a[0] = i;
    i++;
  }
  CERASTES_CHECK(s->a[1] == 1 || s->b == 1);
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
