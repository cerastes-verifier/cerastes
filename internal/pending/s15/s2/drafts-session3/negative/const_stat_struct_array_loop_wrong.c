// expect: error postcondition @ L26
// twin: tests/memory/const_stat_struct_array_loop.c
// mode: c23, c++20
// Pins: a loop of a holder over an `int` array member of a `const` structure: the invariant carries the member's rows (value and flag of each element) and the liveness
#include <cerastes.h>
#include <stddef.h>

struct tab {
  int scale;
  int w[3];
};

static const struct tab T = {2, {10, 20, 30}};

int sum(void)
    CERASTES_ENSURES(r, r == 30)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == (i == 0 ? 0 : i == 1 ? 10 : i == 2 ? 30 : 60))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s = s + T.w[i];
    i = i + 1;
  }
  return s;  // <- here
}

int main(void)
{
  int r = sum();
  return r - 60;
}
