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

int h(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct pair *t = (struct pair *)malloc(sizeof(struct pair));
  free(t);
  return 0;
}
