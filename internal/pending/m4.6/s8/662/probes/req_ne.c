// probe: a bodiless contract whose REQUIRES states a pointer != (obligation at the call is the model's identity)
#include <cerastes.h>
#include <stdbool.h>

int differ(char *a, char *b)
    CERASTES_REQUIRES(a != b)
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return differ(&x[1], &y[0]);
}
