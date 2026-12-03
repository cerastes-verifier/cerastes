#include <cerastes.h>
void f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0] < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[0] == cerastes_old(p[0]) + 1 && p[1] == cerastes_old(p[1]))
{
  int *e = p + 2;
  ++*(e - 2);
}
