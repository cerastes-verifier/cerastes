// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_calls.c
// Pins: three calls, the second result's block dropped: the clause stands at each call site
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace; on the frozen base false alarms at the two other frees and no leak
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void three_nulls(void)
{
  int **z = NULL;
  int **p = make(z);
  int **q = make(z);
  int **s = make(z);
  free(*p);
  free(*s);
}  // <- here
