#include <cerastes.h>
#include <stddef.h>
struct W { int a[4]; int n; };
struct T { struct W v[2]; int k; };
void cp(struct T *p, int i, int j)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->v[i] = p->v[j];
}
int loc(void)
{
  struct T t = {{{{1, 2, 3, 4}, 5}, {{6, 7, 8, 9}, 10}}, 11};
  t.v[1] = t.v[0];
  return t.v[1].a[2];
}
