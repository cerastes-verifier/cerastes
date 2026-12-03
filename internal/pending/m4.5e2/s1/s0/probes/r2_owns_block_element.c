#include <cerastes.h>
#include <stdlib.h>

struct N {
  int *q;
};

int f(struct N *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_owns_block(a[1].q))
{
  (void)a;
  return 0;
}
