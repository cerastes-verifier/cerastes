// audit B2 clean probe cg3_ok.c: owning global g handed back by ensures owns(g): twin: the owner holds the start at entry and at every back edge (invariant *pp == start), the interior only inside the body (correct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static int *g = NULL;

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return -1;
  }
  *g = 1;
  int **pp = &g;
  int *start = *pp;
  int *in = start + 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && *pp == start)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = in;
    a[i] = *start;
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    *pp = start;
    i += 1;
  }
  return 0;
}
