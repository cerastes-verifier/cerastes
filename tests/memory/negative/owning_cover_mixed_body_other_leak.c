// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/owning_cover_mixed_body.c
// Pins: a block the body drops is reported beside the block the clause hands out: the leak row's exemption names that block only
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: leak at the closing brace of make
// Changed after the first mutation run: the dropped allocation stands under the null test of the block that is handed out, so that a leak row weakened to exempt everything there is seen too
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int *a CERASTES_OWNING;
  int *b;
};

int **make(CERASTES_OWNING struct pair *s, int c)
    CERASTES_REQUIRES(s != NULL)
    CERASTES_ENSURES(r, s->a == cerastes_old(s->a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  if (c != 0) {
    return &s->a;
  }
  s->b = (int *)malloc(sizeof(int));
  if (s->b != NULL) {
    *s->b = 1;
    int *t = (int *)malloc(sizeof(int));
    (void)t;
  }
  return &s->b;
}  // <- here

void use(void)
{
  struct pair v = {NULL, NULL};
  struct pair w = {NULL, NULL};
  int **p = make(&v, 0);
  free(*p);
  int **q = make(&w, 0);
  free(*q);
}
