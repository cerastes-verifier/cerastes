#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(struct pair *s, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns_block(s))
    CERASTES_ENSURES(res, res == 0 && cerastes_owns_block(s))
{
  s->a = 1; s->b = 1;
  int *r = &s->b;
  struct pair *u = s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_block(u))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 2;
    u->a = 3;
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
