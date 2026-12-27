// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: contracts that are well-formed only with the values of the block's leaves (no division by zero, no overflow): an `int`, a nested member, a `bool`, an enumeration and a pointer
// From Audit G's probe wf01 (note 7)
#include <cerastes.h>
#include <stddef.h>

enum mode { OFF, ON };

struct inner {
  int d;
};

struct config {
  int n;
  bool on;
  enum mode m;
  int *to;
  struct inner in;
  int big;
};

static int cell = 1;
static const struct config K = {3, true, ON, &cell, {5}, 1000000};

int f1(int x)
    CERASTES_REQUIRES(0 <= x && x <= 1000)
    CERASTES_ENSURES(r, r == x * K.n + 100 / K.in.d)
{
  return x * K.n + 20;
}

int f2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 1000 && K.on && K.m == ON && K.to != NULL)
    CERASTES_ENSURES(r, r == x / (K.m == ON ? K.n : 0))
{
  return x / 3;
}

int f3(int x)
    CERASTES_REQUIRES(0 <= x && x <= 1000)
    CERASTES_ENSURES(r, x * K.big >= 0 && r == 0)
{
  return x - x;
}

int f4(int y)
    CERASTES_REQUIRES(1 <= y && y <= 100 && K.n == 3)
    CERASTES_ENSURES(r, K.n / y == K.n / y && r == 0)
{
  return y - y;
}

int main(void)
{
  int a = f1(2);
  int b = f2(9);
  CERASTES_CHECK(a == 26 && b == 3);
  int c = f3(5);
  int d = f4(1);
  CERASTES_CHECK(c == 0 && d == 0);
  return (a - 26) + (b - 3) + c + d;
}
