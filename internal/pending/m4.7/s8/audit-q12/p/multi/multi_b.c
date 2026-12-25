#include "holder.h"
#include <stdlib.h>
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  struct holder *h = create();
  CERASTES_UNFOLD(armed(h));
  CERASTES_CHECK(h->cb == inc);
  int same = 0;
  if (h->cb == inc) {
    same = 1;
  }
  CERASTES_CHECK(same == 1);
#ifdef AUD
  printf("h->cb == inc: %d\n", same);
#endif
  free(h);
  return 0;
}
