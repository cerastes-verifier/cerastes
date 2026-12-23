// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_route.c
// Pins: a block the body drops is reported beside the block the clause hands out: the leak row's exemption names that block only
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: leak at the closing brace of make
// Changed after the first mutation run: the dropped allocation stands under the null test of the block that is handed out, so that a leak row weakened to exempt everything there is seen too
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, int c)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  static struct cell s;
  if (c == 2) {
    s.m = NULL;
    return &s.m;
  }
  *p = (int *)malloc(sizeof(int));
  if (*p != NULL) {
    **p = 1;
    int *t = (int *)malloc(sizeof(int));
    (void)t;
  }
  return p;
}  // <- here
