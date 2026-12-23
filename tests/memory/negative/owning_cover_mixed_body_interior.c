// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/owning_cover_mixed_body.c
// Pins: the plain member receives the address of an int: where the result is that member the clause is false at the return
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the return of &s->b; on the frozen base verified (a wrong verdict)
#include <cerastes.h>
#include <stdlib.h>

static int x;

struct pair {
  int *a CERASTES_OWNING;
  int *b;
};

int **make(CERASTES_OWNING struct pair *s, int c)
    CERASTES_REQUIRES(s != NULL && s->a == NULL)
    CERASTES_ENSURES(r, s->a == cerastes_old(s->a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  if (c != 0) {
    return &s->a;
  }
  s->b = &x;
  return &s->b;  // <- here
}
