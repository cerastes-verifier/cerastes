#include <cerastes.h>
#include <stdlib.h>

int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  CERASTES_CHECK(cerastes_owns_block(p));
  free(p);
  return 0;
}
