#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2))
{
  (void)p;
  return 0;
}
