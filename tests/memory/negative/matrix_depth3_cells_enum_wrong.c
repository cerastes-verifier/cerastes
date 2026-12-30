// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_cells.c
// Pins: 0064 item 13 (Three dimensions) and items 2 and 3: a cell of a cube of an enumeration that the write did not
// reach keeps its listed enumerator
// Pre-registered before any run (M4.8 session 1, pairs): 1 error, `check` at the marked line
#include <cerastes.h>

enum color { RED, GREEN };

int enums(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  enum color e[2][2][2] = {{{RED, RED}, {RED, RED}}, {{RED, RED}, {RED, RED}}};
  e[i][j][l] = GREEN;
  CERASTES_CHECK(e[1][1][1] == GREEN);  // <- here
  return e[0][0][0] == RED ? 0 : 1;
}
