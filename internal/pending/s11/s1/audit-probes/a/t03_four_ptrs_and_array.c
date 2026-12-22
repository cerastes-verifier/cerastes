#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct quad { int a; int b; int c; int d; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  struct quad *s = (struct quad *)malloc(sizeof(struct quad));
  if (s == NULL) { free(p); return -1; }
  s->a = 1; s->b = 1; s->c = 1; s->d = 1;
  int *w = &s->a;
  int *x = &s->b;
  int *y = &s->c;
  int *z = &s->d;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *w = 6;
    *x = 7;
    *y = 8;
    *z = 9;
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
