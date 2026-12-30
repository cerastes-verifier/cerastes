// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/loop_below_nest.c
// Pins: record 0085 item 6: the innermost of three loops writes the kept element v[0].x, a second index of the leaf, so no loop of the nest keeps it
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int three(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 0;
  int n = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    j = 0;
    CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      CERASTES_INVARIANT(1 <= i && i <= 4)
      CERASTES_DECREASES(4 - i)
      while (i < 4) {
        v[i].x = 5;
        v[0].x = 9;
        i = i + 1;
      }
      j = j + 1;
    }
    n = n + 1;
  }
  CERASTES_CHECK(v[0].x == 0);  // <- here
  return v[0].x * 0;
}

int main(void)
{
  return three();
}
