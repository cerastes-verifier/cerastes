// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_carried.c
// Pins: the caller drops the block of r->q that the clause hands it (the free removed): question 727's shape through a carried cover; a conjunct left true under the whole cover verifies this
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace of use; on the frozen base verified (measured: the wrong verdict)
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
}  // <- here
