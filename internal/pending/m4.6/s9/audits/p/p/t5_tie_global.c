#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *g;

void tie(char *q)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == cerastes_old(g) && g == q);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g = &x[1];
  tie(&y[0]);
  g = NULL;
  return 1;
}
