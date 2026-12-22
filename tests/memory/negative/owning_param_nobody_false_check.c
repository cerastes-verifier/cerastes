// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_free.c
// Pins: the contract says nothing about whether *p is null: the clause gives the block and no value fact
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: check at the check only; on the frozen base check and lifetime, both at the check
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int **q = NULL;
  int **p = make(q);
  CERASTES_CHECK(*p == NULL);  // <- here
  free(*p);
}
