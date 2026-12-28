// expect: error permission @ L23
// expect: error permission @ L30
// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a store through a written cast into a frozen array: a structure's leaf, a matrix cell, a pointer element
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static int g = 3;

void leaf(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const struct P t[2] = {{n, 2}, {3, 4}};
  int *e = (int *)&t[1].y;
  *e = 9;  // <- here
}

void cell(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  int *e = (int *)&m[1][1];
  *e = 9;  // <- here
}

void ptr(void)
{
  int *const q[2] = {&g};
  int **s = (int **)&q[1];
  *s = &g;  // <- here
}

int main(void)
{
  return 0;
}
