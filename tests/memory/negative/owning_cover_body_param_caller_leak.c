// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_param_caller.c
// Pins: the caller of a body frees only where the result is not its own cell and drops the block there: a conjunct left true under the whole cover verifies this
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: leak at the closing brace of use (the shape was run by Audit A on frozen/a1, probe b4)
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  *p = (int *)malloc(sizeof(int));
  if (*p != NULL) {
    **p = 1;
  }
  return p;
}

void use(void)
{
  int *c = NULL;
  int **q = make(&c);
  if (q != &c) {
    free(*q);
  }
}  // <- here
