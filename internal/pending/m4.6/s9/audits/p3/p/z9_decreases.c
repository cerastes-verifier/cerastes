#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
void g2(char *a, char *b)
    CERASTES_ENSURES(1)
    CERASTES_DECREASES(a == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  g2(&x[1], &y[0]);
  return 1;
}
