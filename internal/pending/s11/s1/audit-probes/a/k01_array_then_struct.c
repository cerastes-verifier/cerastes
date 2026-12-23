#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  int *b = (int *)malloc(n * sizeof(int));
  if (b == NULL) { return -1; }
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) { free(b); return -1; }
  s->a = 0; s->b = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || s->b == i - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    b[i] = 1;
    s->a = i;
    s->b = i;
    i++;
  }
  free(s);
  free(b);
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
