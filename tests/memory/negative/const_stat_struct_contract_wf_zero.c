// expect: error division-by-zero @ L50
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract_wf.c
// Pins: a divisor in an `ensures` is 0 by the value of a nested member (`K.in.d - 5`)
// Expected from record 0078 item 5 (S15), before any run of the file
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
    CERASTES_ENSURES(r, K.n / (K.in.d - 5) == K.n / (K.in.d - 5) && r == 0)  // <- here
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
