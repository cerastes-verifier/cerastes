// Parked (S16 s1): three calls with real cells, over plan section 4 by il-analyst-a's hand edit (101 s); for a timing
// on lane A's binary (minimum of three runs). The program of il-analyst-a's probe p6.c.
#include <cerastes.h>
#include <stdlib.h>

int **make(CERASTES_OWNING int **p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int *c = NULL;
  int *d = NULL;
  int *e = NULL;
  int **a = make(&c);
  int **b = make(&d);
  int **f = make(&e);
  free(*a);
  free(*b);
  free(*f);
}
