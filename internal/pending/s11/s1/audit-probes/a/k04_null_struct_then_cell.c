#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));
void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));
int f(struct pair *o, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && (o == NULL || cerastes_owns(*o)))
    CERASTES_ENSURES(res, (o == NULL || cerastes_owns(*o)))
{
  int *b = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *b = i;
    if (o != NULL) { o->b = i; }
    i++;
  }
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
