// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_arr_local_jumps.c
// Pins: the `return` from inside the loop body claimed to give the next number
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int scan(int stop)
    CERASTES_REQUIRES(0 <= stop && stop <= 3)
    CERASTES_ENSURES(r, r == stop + 1)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= stop)
  CERASTES_DECREASES(stop - i)
  while (1) {
    const struct P t[1] = {{i, stop}};
    const int m[1][2] = {{i, 1}};
    if (t[0].y == i) {
      return m[0][0];  // <- here
    }
    i = i + 1;
  }
}

int main(void)
{
  return 0;
}
