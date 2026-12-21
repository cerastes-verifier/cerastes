#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct mid {
  struct leaf *b CERASTES_OWNING;
  int m;
};

void swap_in(struct mid *a CERASTES_NOT_INVALIDATING, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && a->b == n);

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct mid m = {NULL, 0};
  swap_in(&m, NULL);
  return m.b == NULL ? 1 : 0;
}
