#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  CERASTES_OWNING int *o = q + 1;
  free(q);
  return 0;
}
