// probe o02
#include <cerastes.h>
#include <stdlib.h>

struct onode {
  CERASTES_OWNING struct onode *next;
  int value;
};

struct oholder {
  struct onode *plain_head;
  int tag;
};

void okeep(struct onode **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && (*n == NULL || cerastes_owns_block(*n)))
    CERASTES_ENSURES(cerastes_owns(*n) && (*n == NULL || cerastes_owns_block(*n)))
{
  CERASTES_CHECK(1 == 0); // WRONG check (or refused)
  (void)n;
}
