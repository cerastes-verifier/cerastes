#include <cerastes.h>
struct Q { int a[2]; int k; };
#define BACK(p) ((p) - 1)
int f(struct Q *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 3) && r == a[0].a[1])
{
  struct Q *p = a + 1;
  struct Q t = *BACK(p);
  return t.a[1];
}
