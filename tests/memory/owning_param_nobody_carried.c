// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an owning struct box * parameter carries the block of its owning field, so a function without a body states the clause of *r under the negation of the cover: with requires(p == NULL) the cover is false and the caller receives the block and frees it
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base invalid-free at the free (measured; the narrower form verified on hand-edited Viper)
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int *q CERASTES_OWNING;
};

struct box *make(CERASTES_OWNING struct box *p)
    CERASTES_REQUIRES(p == NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void use(void)
{
  struct box *r = make(NULL);
  free(r->q);
}
