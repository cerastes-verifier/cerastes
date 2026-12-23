// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/owning_cover_mixed_body.c
// Pins: the caller of a bodied mixed cover drops the block where the result is the plain member: there the clause hands it over
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: leak at the closing brace of use (the same drop as Audit A's probe m3 on frozen/a1)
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
  }
  return &s->b;
}

void use(void)
{
  struct pair v = {NULL, NULL};
  int **p = make(&v, 0);
  if (p != &v.b) {
    free(*p);
  }
}  // <- here
