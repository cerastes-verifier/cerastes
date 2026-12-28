// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_arr_matrix_reader.c
// Pins: a sum of the cells of a `const` matrix claimed one short
#include <cerastes.h>
#include <stddef.h>
static const int M[2][2] = {{1, 2}, {3, 4}};

int use(void)
    CERASTES_ENSURES(r, r == 9)
{
  return M[0][0] + M[0][1] + M[1][0] + M[1][1];  // <- here
}
