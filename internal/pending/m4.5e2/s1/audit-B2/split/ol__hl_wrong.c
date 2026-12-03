// audit B2 probe ol.c: an address-taken owning LOCAL stepped through an int ** alias inside a loop (the carrier family of loop_token_exemption) [split: hl_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

// a plain (non-owning) local holder stepped inside a loop, then the loop ends and the function returns without free: leak
int hl_wrong(void)
{
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return -1;
  }
  *h = 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) {
      h++;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}
