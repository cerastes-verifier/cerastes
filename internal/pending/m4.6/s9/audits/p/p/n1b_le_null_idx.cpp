#include <cerastes.h>

bool le(char *p, int i)
    CERASTES_REQUIRES(i == 0)
    CERASTES_ENSURES(r, r == (p <= p + i));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  bool s = le(nullptr, 0);
  if (s) {
    return 1;
  }
  return 0;
}
