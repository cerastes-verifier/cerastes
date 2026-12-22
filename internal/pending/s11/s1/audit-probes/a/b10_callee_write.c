#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
void set9(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 9);
int f(struct pair *s, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(*s))
    CERASTES_ENSURES(res, cerastes_owns(*s))
{
  s->a = 1; s->b = 1;
  int *r = &s->b;
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    set9(r);
    x = *r;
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
