// audit B2 probe gl2.c (gl.c with *g = 1 after each malloc, so the twins can verify): an owning global given an interior value through an int ** alias, a loop that touches memory, no free [split: gstep_back_ok]
// (each function: one fault, or none for a twin marked _ok)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

// interior made in the body through the alias, the loop never allocates and has no site: no back-edge leak row; g stepped every
// iteration and stepped back on the next -- correct
int gstep_back_ok(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return -1;
  }
  *g = 1;
  int **pp = &g;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    (*pp)--;
    a[i] = i;
    (*pp)++;
    i += 1;
  }
  (*pp)--;
  return 0;
}
