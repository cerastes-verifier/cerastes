#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 20)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) { free(p); return -1; }
  s->a = 0; s->b = 0;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    p[i] = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      *r = j;
      if (j == 7) { break; }
      p[i] = j;
      j++;
    }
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
