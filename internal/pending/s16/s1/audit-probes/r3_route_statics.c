#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(int c)
    CERASTES_ENSURES(r, cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  static struct cell s;
  static int *g;
  if (c == 2) {
    s.m = NULL;
    return &s.m;
  }
  g = (int *)malloc(sizeof(int));
  if (g != NULL) {
    *g = 1;
  }
  return &g;
}
