// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a leaf cover over two members that are not owning: the parameter's atom holds the cells s->m and s->k and no block, so the caller receives the block of *r wherever r points
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base a false alarm at the free
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING struct cell *s)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  struct cell c = {NULL, NULL};
  int **p = make(&c);
  free(*p);
}
