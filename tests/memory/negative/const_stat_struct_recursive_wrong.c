// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_recursive.c
// Pins: each level adds `step.x`, which is 3
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 5)
    CERASTES_ENSURES(r, r == 4 * n)
    CERASTES_DECREASES(n)
{
  static const struct point step = {3, 4};
  const int *p = &step.x;
  if (n == 0) {
    return 0;
  }
  int s = walk(n - 1);
  return s + *p;  // <- here
}

int main(void)
{
  int v = walk(4);
  CERASTES_CHECK(v <= 20);
  return v - 12;
}
