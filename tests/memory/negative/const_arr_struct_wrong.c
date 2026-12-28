// expect: error postcondition @ L22
// expect: error postcondition @ L28
// expect: error postcondition @ L34
// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a wrong value of a middle member, of the last element's last leaf and of a zero-filled one of an array of structures, and in `main`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[4] = {{1, 2}, {3, 4}, {5, 6}};

int middle(void)
    CERASTES_ENSURES(r, r == 3)
{
  return T[1].y;  // <- here
}

int last(void)
    CERASTES_ENSURES(r, r == 5)
{
  return T[2].y;  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 1)
{
  return T[3].y;  // <- here
}

int main(void)
{
  struct P t = T[1];
  CERASTES_CHECK(t.y == 3);  // <- here
  return t.x;
}
