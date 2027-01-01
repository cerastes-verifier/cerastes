// H13: malloc(n * sizeof(int)) where the product wraps to 4 bytes; the model may take the length for n
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
int fill(size_t n)
    CERASTES_REQUIRES(n >= 2)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[1] = 7;
  int r = p[1];
  free(p);
  return r - 7;
}
int main(void)
{
  size_t n = ((size_t)1 << 62) + 1;
  return fill(n);
}
