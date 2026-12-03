#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[1]))
{
  (void)p;
  return 0;
}
