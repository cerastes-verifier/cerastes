#include <cerastes.h>
#include <stddef.h>

int local_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q++;
  return 0;
}

int local_pre(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  ++q;
  return 0;
}

int local_postdec(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  q--;
  return 0;
}

int param_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  p++;
  return 0;
}

int cell_post(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
{
  int *q = p;
  int **pp = &q;
  (*pp)++;
  return 0;
}
