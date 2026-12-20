// probe e6: a top-level conjunct, no result involved: the function "only returns when a == b"; both operands are inputs
#include <cerastes.h>

void must_equal(char *a, char *b)
    CERASTES_ENSURES(a == b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  must_equal(&x[1], &y[0]);
  return 1;
}
