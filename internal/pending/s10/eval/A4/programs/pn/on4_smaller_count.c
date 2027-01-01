#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static int last(int n, int *p CERASTES_OWNING_N(n))
    CERASTES_REQUIRES(n >= 1)
{
  int r = 0;
  if (p != NULL) {
    r = p[n - 1];
  }
  free(p);
  return r;
}

int main(void)
{
  size_t n = 3;
  int *p = (int *)malloc(n * sizeof(int));
  if (p != NULL) {
    p[0] = 0;
    p[1] = 0;
  }
  if (last(2, p) != 0) {
    return 1;
  }
  return 0;
}
