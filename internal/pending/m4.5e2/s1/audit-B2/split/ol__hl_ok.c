// audit B2 probe ol.c: an address-taken owning LOCAL stepped through an int ** alias inside a loop (the carrier family of loop_token_exemption) [split: hl_ok]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

// a plain local holder stepped in a loop and back, then freed: correct
int hl_ok(void)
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
    h++;
    h--;
    a[i] = i;
    i += 1;
  }
  free(h);
  return 0;
}
