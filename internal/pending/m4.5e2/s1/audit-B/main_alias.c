// audit B probe: an owning global stepped through an alias in main, never freed
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return 1;
  }
  int **pp = &g;
  (*pp)++;
  return 0;
}
