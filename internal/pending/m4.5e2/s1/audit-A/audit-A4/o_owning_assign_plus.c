#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 7;
  p = p + 1;
  return 0;
}
