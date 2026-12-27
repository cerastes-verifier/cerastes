// expect: error invariant-preserved @ L26
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_three.c
// Pins: the body adds the three blocks' values, 6: the invariant `s <= 5 * i` is not preserved
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 1;
static const int B = 2;

int third(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const int C = 3;
  const int *p = &C;
  return *p;
}

int main(void)
{
  const int *p = &A;
  const int *q = &B;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 5 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *p + *q + third();
    i++;
  }
  (void)s;
  return 0;
}
