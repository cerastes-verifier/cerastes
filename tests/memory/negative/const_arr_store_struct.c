// expect: error permission @ L20
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a store through a written cast at each depth of an array of structures: a member, and an element of a member array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int w[2];
};

static const struct P T[2] = {{1, {2, 3}}, {4, {5, 6}}};

void member(void)
{
  int *e = (int *)&T[1].x;
  *e = 9;  // <- here
}

void element(void)
{
  int *e = (int *)&T[1].w[1];
  *e = 9;  // <- here
}

int main(void)
{
  return T[0].x - 1;
}
