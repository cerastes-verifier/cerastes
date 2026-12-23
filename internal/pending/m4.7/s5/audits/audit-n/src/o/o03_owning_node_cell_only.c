// probe o03
#include <cerastes.h>
#include <stdlib.h>

struct onode {
  CERASTES_OWNING struct onode *next;
  int value;
};

void oset(struct onode **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  *n = NULL;
  CERASTES_CHECK(1 == 0); // WRONG check (or refused)
}
