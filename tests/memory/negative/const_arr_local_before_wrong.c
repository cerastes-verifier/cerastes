// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/const_arr_local_before.c
// Pins: the value returned before the declaration claimed different
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int f(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 1)
{
  if (n == 0) {
    return 0;  // <- here
  }
  const struct P t[1] = {{1, 2}};
  return t[0].x;
}

int main(void)
{
  return 0;
}
