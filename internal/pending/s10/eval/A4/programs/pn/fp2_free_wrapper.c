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

typedef void rel_fn(int *p);
static void rel(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  free(p);
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  rel_fn *f = rel;
  f(p);
  free(p);
  return 0;
}
