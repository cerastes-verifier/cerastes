#include <cerastes.h>
#include <stddef.h>
struct W { int a[4]; int n; };
struct T { struct W v[2]; int k; };
int f(struct T *p, int c)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  (void)c;
  return 0;
}
