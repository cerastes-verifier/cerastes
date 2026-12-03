// audit B2 probe ol.c: an address-taken owning LOCAL stepped through an int ** alias inside a loop (the carrier family of loop_token_exemption) [split: hl_fresh_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

// a plain local holder overwritten with a fresh malloc each iteration (no free): leak at the back edge
int hl_fresh_wrong(void)
{
  int *h = NULL;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h = (int *)malloc(sizeof(int));
    a[i] = i;
    i += 1;
  }
  free(h);
  return 0;
}
