#include <cerastes.h>
#include <stdbool.h>

int need(char *a, char *b)
    CERASTES_REQUIRES(a <= b)
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[2] = {0, 0};
  return need(&x[0], &x[1]);
}
