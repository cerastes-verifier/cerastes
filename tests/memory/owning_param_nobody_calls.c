// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: several calls of a function without a body in one caller: two with real cells and three with null arguments (plan section 4: under 60 s a mode; three calls with real cells measured over 60 s and are not registered)
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes, under 60 s a mode; on the frozen base false alarms at the frees
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void two_cells(void)
{
  int *a = NULL;
  int *b = NULL;
  int **p = make(&a);
  int **q = make(&b);
  free(*p);
  free(*q);
}

void three_nulls(void)
{
  int **z = NULL;
  int **p = make(z);
  int **q = make(z);
  int **s = make(z);
  free(*p);
  free(*q);
  free(*s);
}
