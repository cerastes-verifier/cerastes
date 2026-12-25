#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  struct holder *h = create();
  CERASTES_CHECK(is_inc(h));
  CERASTES_UNFOLD(armed(h));
  int same = 0;
  if (h->cb == inc) { same = 1; }
  free(h);
  CERASTES_CHECK(same == 1);
#ifdef AUD
  printf("%d\n", (same == 1) ? 1 : 0);
#endif
  return 0;
}
