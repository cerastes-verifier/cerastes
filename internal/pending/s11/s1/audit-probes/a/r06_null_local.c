#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) { free(p); return -1; }
  s->a = 1; s->b = 1;
  int *z = NULL;
  int *r = &s->b;
  int *t = &s->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (z != NULL) { *z = 1; }
    *r = 9;
    *t = 8;
    p[i] = 1;
    i++;
  }
  free(s);
  free(p);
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
