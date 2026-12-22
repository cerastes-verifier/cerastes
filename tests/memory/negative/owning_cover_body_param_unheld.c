// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_param.c
// Pins: the allocation is dropped: the body returns its parameter and holds no block of *p, which a file that only declares make would assume
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the return; on the frozen base verified (a wrong verdict)
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  return p;  // <- here
}
