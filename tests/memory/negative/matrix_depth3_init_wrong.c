// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_init.c
// Pins: 0064 items 13 (Three dimensions) and 6: the zero fill and the listed values of a partial list are exact: the six cells of {{{1, 2, 3, 4}, {5}}, {{9}}} sum to 18, so a postcondition of 19 fails at the return (the zero-filled cells are known to be zero, not merely initialized)
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: the one error
#include <cerastes.h>

int partial(void)
    CERASTES_ENSURES(r, r == 19)
{
  int c[2][3][4] = {{{1, 2, 3, 4}, {5}}, {{9}}};
  return c[0][0][3] + c[0][1][0] + c[0][1][1] + c[0][2][3] + c[1][0][0] + c[1][2][3];  // <- here
}
