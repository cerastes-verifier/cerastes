#include <cerastes.h>
#include <stdbool.h>

bool lt(char *a, char *b)
    CERASTES_ENSURES(r, r == (a < b));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = lt(&x[1], &y[0]);
  if (s) { return 1; }
  return 0;
}
