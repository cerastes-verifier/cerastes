#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));
void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  int *b = get();
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) { put(b); return -1; }
  s->a = 0; s->b = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || (s->b == i - 1 && *b == i - 1)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *b = i;
    s->a = i;
    s->b = i;
    i++;
  }
  CERASTES_CHECK(*b == n - 1 && s->b == n - 1);
  free(s);
  put(b);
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
