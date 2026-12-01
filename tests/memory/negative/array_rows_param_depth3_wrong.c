// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3.c
// Pins: 0064 item 7: the cell written is 5, so the postcondition a[i][j][l] == 6 fails at the closing brace of the void function
// Pre-registered from record 0064 item 7 (Part E), before any run: the one error
#include <cerastes.h>

void put(int a[][2][3], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[i][j][l] == 6)
{
  (void)n;
  a[i][j][l] = 5;
}  // <- here
