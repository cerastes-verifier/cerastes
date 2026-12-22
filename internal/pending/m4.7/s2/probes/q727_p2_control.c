#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING char **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  char **q = NULL;
  int **p = make(q);
}
