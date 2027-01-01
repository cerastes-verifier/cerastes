#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 0;
  p[1] = 0;
  int *q = p + 1;
  int r = (int)(q - (p + (free(p), 0)));
  return r - 1;
}
