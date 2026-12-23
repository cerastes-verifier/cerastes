// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a caller of a body under a cover that carries nothing receives the block of *r, also where r is its own cell, and frees it
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: verified (the shape was run by Audit A on frozen/a1, probe b4)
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
  free(*q);
}
