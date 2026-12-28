// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_mem_fnptr.c
// Pins: `check(false)` at the end of `main`
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>

static int inc(int x)
    CERASTES_ENSURES(r, x == INT_MAX || r == x + 1)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*const cb)(int);
  int k;
};

int main(void)
{
  struct ops a = {inc, 0};
  int r = a.cb(1);
  a.k = 7;
  CERASTES_CHECK(a.cb == inc && a.k == 7);
  if (a.cb != inc || a.k != 7 || r != 2) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
