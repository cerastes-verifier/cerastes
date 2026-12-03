#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *e = p + 1;
  free(e - 1);
  return 0;
}
