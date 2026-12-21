#include <cerastes.h>
#include <stdbool.h>

char *mid(char *a, char *b)
    CERASTES_ENSURES(r, a <= r && r <= b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = mid(&x[1], &y[0]);
  (void)q;
  return 1;
}
