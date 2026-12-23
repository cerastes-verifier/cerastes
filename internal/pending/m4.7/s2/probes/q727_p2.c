#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int **q = NULL;
  int **p = make(q);
}
