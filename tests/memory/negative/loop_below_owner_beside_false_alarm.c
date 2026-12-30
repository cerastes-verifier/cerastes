// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/loop_below_index.c
// Pins: record 0085 items 4 and 6, a FALSE ALARM that stays (M8, internal/notes/m8.md, "From S20 session 1"): the loop also allocates a block of int, stores *q = 4 and frees it. free(q) of an int block, and also *q = 4, may reach every int (item 4), so the loop keeps no value of x below i and v[0].x, which is never written, is not kept (with a block of another type, such as long, the lines are there)
#include <cerastes.h>
#include <stdlib.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    int *q = (int *)malloc(sizeof(int));
    v[i].x = 7;
    if (q != NULL) {
      *q = 4;
      v[i].y = *q;
      free(q);
    }
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);  // <- here
  return v[0].y * 0;
}

int main(void)
{
  return tail();
}
