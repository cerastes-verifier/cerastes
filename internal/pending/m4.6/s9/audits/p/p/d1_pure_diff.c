#include <cerastes.h>
#include <stdbool.h>

CERASTES_PURE bool eqp(const char *a, const char *b)
{
  return a - b == 0;
}

bool same(const char *a, const char *b)
    CERASTES_ENSURES(r, r == eqp(a, b));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
