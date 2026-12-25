#include "ctr.h"
#include <stddef.h>
#include <stdlib.h>
#ifdef AUD
#include <stdio.h>
#endif
CERASTES_PREDICATE static bool armed(struct holder *h) { return cerastes_owns_block(h) && h->cb == inc; }
int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) { abort(); }
  h->cb = NULL;
  set(h);
  CERASTES_FOLD(armed(h));
  CERASTES_UNFOLD(armed(h));
  int same = 0;
  if (h->cb == inc) { same = 1; }
  CERASTES_CHECK(same == 1);
#ifdef AUD
  printf("same %d\n", same);
#endif
  free(h);
  return 0;
}
