// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/loop_below_index.c
// Pins: record 0085 item 6, a FALSE ALARM that stays: the loop stores the leaf x at two indexes, i and j (j is 1 throughout, so v[0].x is never written), and the rule takes one index only, so the loop keeps no value of x below i; a written quantified invariant is the way out
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int j = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4 && j == 1)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    v[i].x = 7;
    v[j].x = 9;
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);  // <- here
  return v[0].x * 0;
}

int main(void)
{
  return tail();
}
