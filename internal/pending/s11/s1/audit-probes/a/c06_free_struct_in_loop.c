#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1 || r == 1)
{
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) { return -1; }
  s->a = 1; s->b = 1;
  int *r = &s->b;
  int i = 0;
  int y = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 1) { free(s); }
    if (i == 0) { *r = 1; }
    i++;
  }
  y = *r;
  return y;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
