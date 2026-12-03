#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  free(p + 1);
  return 0;
}
