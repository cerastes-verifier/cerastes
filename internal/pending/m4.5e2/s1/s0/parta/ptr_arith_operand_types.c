// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: the integer operand is any integer type and its value the offset: an unsigned operand added and subtracted (the exact subtraction, never a negation: trap 3), a plain char (no char_subscripts: no compiler warns) and a bool, on either side
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

int unsigned_add(unsigned u)
    CERASTES_REQUIRES(u <= 2U)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + u;
  return a[0];
}

int unsigned_sub(unsigned u)
    CERASTES_REQUIRES(u <= 2U)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 2;
  [[maybe_unused]] int *q = e - u;
  return a[0];
}

int char_operand(char c)
    CERASTES_REQUIRES(0 <= c && c <= 2)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = c + a;
  return a[0];
}

int bool_operand(bool b)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + b;
  return a[0];
}
