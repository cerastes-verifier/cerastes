#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  char *x;
  int k;
};

struct mid {
  struct leaf *b CERASTES_OWNING;
  int m;
};

void swap_in(struct mid *a, struct leaf *n CERASTES_OWNING)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->b != NULL && n != NULL)
    CERASTES_ENSURES(cerastes_owns(*a) && a->b == n && a->b->x == cerastes_old(a->b->x));

int f(struct mid *a, struct leaf *n CERASTES_OWNING)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->b != NULL && n != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*a) && r == 0)
{
  swap_in(a, n);
  return 0;
}
