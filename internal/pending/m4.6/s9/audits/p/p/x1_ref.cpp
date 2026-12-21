#include <cerastes.h>

bool same(const char &a, const char &b)
    CERASTES_ENSURES(r, r == (&a == &b));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char x[2] = {0, 0};
  char y[1] = {0};
  bool s = same(x[1], y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
