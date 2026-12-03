// expect: error out-of-bounds @ L15
// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_arith_sub.c
// Pins: 0065 item 2 (trap 3): e - i with e == a + 1 and i == 2 is before the start of a: out-of-bounds, for a signed operand and for an unsigned one (a negation would wrap the unsigned operand into range)
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int before(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 1;
  [[maybe_unused]] int *q = e - i;  // <- here
  return a[0];
}

int before_unsigned(unsigned u)
    CERASTES_REQUIRES(u <= 2U)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 1;
  [[maybe_unused]] int *q = e - u;  // <- here
  return a[0];
}
