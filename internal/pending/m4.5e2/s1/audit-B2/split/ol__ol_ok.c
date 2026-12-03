// audit B2 probe ol.c: an address-taken owning LOCAL stepped through an int ** alias inside a loop (the carrier family of loop_token_exemption) [split: ol_ok]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int ol_ok(void)
{
  CERASTES_OWNING int *v = (int *)malloc(sizeof(int));
  if (v == NULL) {
    return -1;
  }
  *v = 1;
  int **pp = &v;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      (*pp)++;
      (*pp)--;
    }
    a[i] = i;
    i += 1;
  }
  free(v);
  return 0;
}
