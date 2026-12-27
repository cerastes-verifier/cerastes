#include <stdckdint.h>
#include <stdbool.h>
#include <cerastes.h>
bool add(int a, int b, int *r CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*r))
{
  return ckd_add(r, a, b);
}
