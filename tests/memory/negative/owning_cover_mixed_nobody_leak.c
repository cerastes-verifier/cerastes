// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/owning_cover_mixed_nobody.c
// Pins: where r is the plain member the block is the caller's: freeing only elsewhere drops it (a rule that drops under the whole cover verifies this)
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace of use; on the frozen base a false alarm at the free and no leak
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
  int **p = make(&v);
  if (p != &v.b) {
    free(*p);
  }
}  // <- here
