// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a mixed cover over a body: the path that returns the owning member is served by the parameter's own closure, the path that returns the plain member hands its block out through the clause; a caller with two calls
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base leak in make (the plain member's block is held and not handed back) and false alarms in use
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
  struct pair w = {NULL, NULL};
  int **p = make(&v, 0);
  free(*p);
  int **q = make(&w, 0);
  free(*q);
}
