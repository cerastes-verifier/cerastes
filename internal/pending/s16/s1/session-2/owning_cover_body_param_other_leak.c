// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_param.c
// Pins: a block the body drops is reported beside the block the clause hands out: the leak row's exemption names that block only
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: leak at the closing brace of make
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
  int *t = (int *)malloc(sizeof(int));
  (void)t;
  return p;
}  // <- here
