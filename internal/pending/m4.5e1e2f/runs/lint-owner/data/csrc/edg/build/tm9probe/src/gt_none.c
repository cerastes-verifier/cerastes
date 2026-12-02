#include <cerastes.h>
struct W { int a[4]; int n; };
struct T { struct W v[2]; int k; };
static struct T gt;
int f(int c)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt))
{
  (void)c;
  return 0;
}
