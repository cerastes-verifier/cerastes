// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_leaf.c
// Pins: the clause of *r promises a block only where *r is not null, also where the pointer is read through the structure's members: the caller writes **p without a null test
// Written for Commit 1m after the mutation run of record 0055 item 3, "Amended by S16" (question 727): the null test of the assumed clause replaced by true lets this program verify, and no other test of S16 notices it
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
  **p = 2;  // <- here
  free(*p);
}
