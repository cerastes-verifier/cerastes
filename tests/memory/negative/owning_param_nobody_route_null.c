// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_route.c
// Pins: the clause of *r promises a block only where *r is not null, also where the pointer is read through the parameters' cells: the caller writes **q without a null test
// Written for Commit 1m after the mutation run of record 0055 item 3, "Amended by S16" (question 727): the null test of the assumed clause replaced by true lets this program verify, and no other test of S16 notices it
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, CERASTES_OWNING struct cell *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->k == cerastes_old(s->k))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int *c = NULL;
  struct cell v = {NULL, NULL};
  int **q = make(&c, &v);
  **q = 2;  // <- here
  free(*q);
}
