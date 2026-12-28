// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_structs.c
// Pins: a wrong value of a member of an array of structures in a frozen structure
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P e[2];
  int n;
};

int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  const struct A a = {{{1, 2}, {3, 4}}, 2};
  return a.e[1].x;  // <- here
}
