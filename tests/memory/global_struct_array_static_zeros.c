// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0041 item 3: a global array of structures with internal linkage starts with zeros that `main` knows, at a loop
// invariant with a quantifier (the twin negative/global_struct_array_tentative_zeros.c has no `static`)
// Pre-registered (M4.8 session 1, pairs) from a probe of this program on the frozen base, before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct P {
  int x;
  int y;
};

static struct P ga[2];

CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].y = 7;
    i = i + 1;
  }
  return ga[0].x;
}
