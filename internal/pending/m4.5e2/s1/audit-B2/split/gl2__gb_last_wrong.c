// audit B2 probe gl2.c (gl.c with *g = 1 after each malloc, so the twins can verify): an owning global given an interior value through an int ** alias, a loop that touches memory, no free [split: gb_last_wrong]
// (each function: one fault, or none for a twin marked _ok)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

// (b) interior made in the body through the alias at the LAST iteration, the loop names g; fresh by name never: the interior value leaves the loop
int gb_last_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return -1;
  }
  *g = 1;
  int **pp = &g;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g != NULL && i == 2) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}
