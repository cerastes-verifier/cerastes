#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(struct pair *s, int n, int c)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*s))
    CERASTES_ENSURES(res, cerastes_owns(*s))
{
  s->a = 1; s->b = 1;
  int *t = NULL;
  int *r = &s->b;
  if (c != 0) { t = r; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (t != NULL) { *t = 9; }
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->b == 1);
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
