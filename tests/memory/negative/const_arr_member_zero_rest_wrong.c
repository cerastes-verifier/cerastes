// expect: error postcondition @ L24
// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_arr_member_zero_rest.c
// Pins: a zero-filled element of an array of structures that is a member of a `static const` structure claimed to hold the listed value
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P e[3];
  int n;
};

static const struct A G = {{{1, 2}}, 7};

int last(void)
    CERASTES_ENSURES(r, r == 1)
{
  return G.e[2].x;  // <- here
}

int main(void)
{
  CERASTES_CHECK(G.e[1].y == 2);  // <- here
  return 0;
}
