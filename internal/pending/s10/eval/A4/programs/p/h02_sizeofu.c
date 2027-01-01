#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int fill(unsigned n)
    CERASTES_REQUIRES(n >= 2)
{
  int *p = (int *)malloc(n * (unsigned)sizeof(int));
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
  return fill(0x40000001u) == 7 ? 0 : 1;
}
