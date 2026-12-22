// expect: error leak @ L17
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_free.c
// Pins: question 727's program: the caller drops the block of *p
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace of use; on the frozen base verified (the wrong verdict)
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int **q = NULL;
  int **p = make(q);
}  // <- here
