// probe e2 control (the fact is not vacuous: the false case is reachable): an output term (an owned cell) equal to an input, and a VALUE use of a comparison with it: r == (a == *out)
#include <cerastes.h>
#include <stdbool.h>

bool h(char *a, char *b, char **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(r, cerastes_owns(*out) && *out == b && r == (a == *out));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *c = &x[0];
  bool s = h(&y[0], &x[1], &c);
  if (!s) {
    return 1;
  }
  return 0;
}
