// expect: error permission @ L25
// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/const_arr_loop.c
// Pins: a loop writes through a pointer: one set to an element's leaf through a cast, and one to a matrix cell
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};
static const int M[2][2] = {{5, 6}, {7, 8}};

void leaf(void)
{
  int *p = (int *)&T[1].x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *p = i;  // <- here
    i = i + 1;
  }
}

void cell(void)
{
  int *p = (int *)&M[0][1];
  *p = 0;  // <- here
}

int main(void)
{
  return 0;
}
