#include <cerastes.h>
#include <stdbool.h>

bool le(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || !(a <= b));

int distinct(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return le(&x[1], &y[0]);
}
