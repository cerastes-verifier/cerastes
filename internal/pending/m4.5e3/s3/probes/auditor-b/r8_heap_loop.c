#include "h.h"
#include <stdlib.h>
void g(void)
{ struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) { return; }
  h->x = 0; h->y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, h, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { h->x = -1; i = i + 1; }
  free(h); }
