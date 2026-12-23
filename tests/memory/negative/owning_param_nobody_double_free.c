// expect: error invalid-free @ L18
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_free.c
// Pins: the block handed back by the contract without a body is held once: freeing *p twice is a double free
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: invalid-free at the second free only; on the frozen base invalid-free at the first free only
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int **q = NULL;
  int **p = make(q);
  free(*p);
  free(*p);  // <- here
}
