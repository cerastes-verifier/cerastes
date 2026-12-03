#include <cerastes.h>
typedef void V;
typedef const V CV;
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return (CV *)p + 4 == (CV *)p;
}
