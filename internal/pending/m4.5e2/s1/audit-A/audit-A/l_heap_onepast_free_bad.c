#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *q = p + 1;
  free(q - 1);
  return *(q - 1);
}
