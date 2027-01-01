#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int fill(size_t n)
    CERASTES_REQUIRES(n >= 2)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[1] = 7;
  int r = p[1];
  free(p);
  return r;
}

int main(void)
{
  return fill(((size_t)1 << 62) + 1) == 7 ? 0 : 1;
}
