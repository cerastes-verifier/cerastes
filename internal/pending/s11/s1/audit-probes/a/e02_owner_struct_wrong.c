#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0 || res == -1)
{
  CERASTES_OWNING struct pair *v = (struct pair *)malloc(sizeof(struct pair));
  if (v == NULL) { return -1; }
  v->a = 1; v->b = 1;
  int *r = &v->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    v->a = i;
    i++;
  }
  CERASTES_CHECK(v->b == 1);
  free(v);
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
