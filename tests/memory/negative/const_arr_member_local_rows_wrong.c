// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_rows.c
// Pins: the last cell of a matrix member of a frozen structure claimed one short
#include <cerastes.h>
#include <stddef.h>

struct M {
  int m[2][2];
  int n;
};

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  const struct M a = {{{1, 2}, {3, 4}}, 2};
  return a.m[1][1];  // <- here
}
