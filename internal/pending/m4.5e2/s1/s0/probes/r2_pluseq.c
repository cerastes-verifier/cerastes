#include <cerastes.h>
#include <stddef.h>

int local_add(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q += 1;
  return 0;
}

int local_sub(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p + 0 == p ? p : p;
  q -= 1;
  return 0;
}

int param_add(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  p += 1;
  return 0;
}
