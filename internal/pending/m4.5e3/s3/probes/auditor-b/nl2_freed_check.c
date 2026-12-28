#include "h.h"
#include <stdlib.h>
void g(void)
{ struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) { return; }
  h->x = 0; h->y = 0;
  free(h);
  CERASTES_CHECK(cerastes_forall(x_small, h, 1)); }
