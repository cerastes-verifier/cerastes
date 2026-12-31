// expect: error overflow @ L23
// mode: c23, c++20
// twin: tests/memory/loop_below_unsigned.c
// Pins: record 0085 item 6 with record 0022 (nothing wraps): the increment stands outside the test, so the unsigned index can pass its maximum and come round below its entry value: an error of its own, at the increment, and the reason the kept elements may speak of an unsigned index
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(unsigned int i)
    CERASTES_REQUIRES(1U <= i)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int n = 0;
  CERASTES_INVARIANT(1U <= i && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 4U) {
      v[i].x = 7;
    }
    i++;  // <- here
    n++;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int main(void)
{
  return tail(1U);
}
