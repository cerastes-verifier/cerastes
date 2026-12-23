// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 3, 4, 5: implementers that meet their types: a defined one and a declared-only one, one function converted to two contract types and to the plain type, a conversion at the argument of a declared-only function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r > x);

typedef int nonneg_fn(void)
    CERASTES_ENSURES(r, r >= 0);

typedef int digit_fn(void)
    CERASTES_ENSURES(r, r < 10);

int step(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

int step_elsewhere(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r > x);

void register_step(step_fn *s)
    CERASTES_ENSURES(true);

int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int use_step(step_fn *s)
    CERASTES_REQUIRES(s != NULL)
    CERASTES_ENSURES(r, r > 3)
{
  return s(3);
}

int use_digit(nonneg_fn *a, digit_fn *b)
    CERASTES_REQUIRES(a != NULL && b != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  int x = a();
  int y = b();
  CERASTES_CHECK(x >= 0);
  CERASTES_CHECK(y < 10);
  return x > y;
}

int use(void)
{
  register_step(step);
  int (*plain)(void) = one;
  int a = use_step(step);
  int b = use_step(step_elsewhere);
  int c = use_digit(one, one);
  return (a > 3) + (b > 3) + c + (plain() > 0);
}
