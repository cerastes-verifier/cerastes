#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *e = p + 1;
  p = e - 1;
  free(p);
  return 0;
}
