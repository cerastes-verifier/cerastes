// probe e5: a model-weaker occurrence (a positive !=): the caller derives r == 1 from a == b (the same pointer), which holds in C too
#include <cerastes.h>

int w(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || a != b);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  return w(&x[0], &x[0]);
}
