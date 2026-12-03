#include <cerastes.h>

struct P {
  int x;
  int y;
};

void callee(struct P *q)
{
}

int pass(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && n == 3)
{
  callee(&p[n]);
  return 0;
}
