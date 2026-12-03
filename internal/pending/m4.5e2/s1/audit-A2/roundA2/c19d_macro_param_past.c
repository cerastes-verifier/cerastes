#include <cerastes.h>
struct Q { int a[2]; int k; };
#define BACK(p, k) ((p) - (k))
int f(struct Q *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 3))
{
  struct Q *p = a + 1;
  struct Q t = *BACK(p, 2);
  return t.a[1];
}
