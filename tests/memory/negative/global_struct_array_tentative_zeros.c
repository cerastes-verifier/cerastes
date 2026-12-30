// expect: error invariant-entry @ L26
// mode: c23, c++20
// twin: tests/memory/global_struct_array_static_zeros.c
// Pins: F22 (question 2209), kept for M8: `main` does not know the initial zeros of a global array of structures of
// external linkage without an initializer, so the invariant may not hold on entry. That is record 0041 item 3's rule for
// a tentative definition (another unit may define it with a value), not an encoding defect; with `static` it verifies
// Pre-registered (M4.8 session 1, pairs) from internal/pending/s18/s2/probes/auditor-j2/probes/gl1.c on the frozen base
#include <cerastes.h>
#include <stdlib.h>

struct P {
  int x;
  int y;
};

struct P ga[2];

CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].y = 7;
    i = i + 1;
  }
  return ga[0].x;
}
