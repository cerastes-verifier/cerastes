#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P *past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && n == 3)
{
  return &p[n];
}
