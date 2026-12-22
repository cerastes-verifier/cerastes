// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a cover of two terms, one carrying (the owning member a) and one not (the plain member b), in a contract without a body: the caller receives the block of *r except where r is &s->a, so it frees *r unconditionally; two calls
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base a false alarm at each free
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int *a CERASTES_OWNING;
  int *b;
};

int **make(CERASTES_OWNING struct pair *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->a == NULL)
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->a == cerastes_old(s->a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  struct pair v = {NULL, NULL};
  struct pair w = {NULL, NULL};
  int **p = make(&v);
  free(*p);
  int **q = make(&w);
  free(*q);
}
