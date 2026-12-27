// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_arr_local_matrix.c
// Pins: a wrong value of a cell of a frozen matrix
#include <cerastes.h>
#include <stddef.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  return m[1][0];  // <- here
}
