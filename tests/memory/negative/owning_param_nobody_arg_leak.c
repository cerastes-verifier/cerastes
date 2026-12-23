// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_free.c
// Pins: the caller frees only where the result is not its own cell: the block of *p is its own there too, since the parameter's atom holds the cell and no block (this rejects a rule that drops the clause under every cover)
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace of use; on the frozen base a false alarm at the free and no leak
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int *c = NULL;
  int **q = make(&c);
  if (q != &c) {
    free(*q);
  }
}  // <- here
