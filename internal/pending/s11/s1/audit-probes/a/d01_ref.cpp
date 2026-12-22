#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  pair *s = (pair *)malloc(sizeof(pair));
  if (s == NULL) { return -1; }
  s->a = 1; s->b = 1;
  int &x = s->b;
  int *t = &s->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    x = 9;
    *t = 9;
    i++;
  }
  CERASTES_CHECK(s->b == 1 || s->a == 1);
  free(s);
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
