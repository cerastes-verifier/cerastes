// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_free.c
// Pins: an owning field on both the parameter's and the result's structure (the parameter's atom carries the block): the contract of a function without a body cannot show the two blocks distinct and fails its own check (the pairwise row is not under the negation of the cover; fail closed)
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the line of cerastes_owns(*r) only; on the frozen base that error and, in use, the false alarms of a block never received (two invalid-free at the free, permission at the closing brace)
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int *q CERASTES_OWNING;
};

struct box *make(CERASTES_OWNING struct box *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && p->q == cerastes_old(p->q))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));  // <- here

void use(struct box *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct box *r = make(p);
  if (r != p) {
    free(r->q);
  }
}
