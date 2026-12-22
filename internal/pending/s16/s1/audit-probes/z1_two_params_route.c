#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, CERASTES_OWNING struct cell *s)
    CERASTES_REQUIRES(s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int *c = NULL;
  struct cell v = {NULL, NULL};
  int **q = make(&c, &v);
  if (q == &c) {
    if (v.k != NULL) {
      free(v.k);
    }
  } else {
    free(*q);
  }
}
