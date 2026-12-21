#include <cerastes.h>
#include <stdbool.h>

void ord(char *a, char *b)
    CERASTES_ENSURES(a <= b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  ord(&x[1], &y[0]);
  return 1;
}
