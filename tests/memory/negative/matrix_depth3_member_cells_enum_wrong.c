// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_cells.c
// Pins: record 0064 item 13 (shape (ii), v[i].m[j][l]) and items 2 and 3: a cell of an enumeration's matrix member that
// the write did not reach is zero, so not the written enumerator
// Pre-registered before any run (M4.8 session 1, pairs): 1 error, `check` at the marked line
#include <cerastes.h>

enum color { RED, GREEN };
struct WE { enum color m[2][2]; int n; };

int enums(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
{
  struct WE v[2] = {};
  v[1].m[0][1] = GREEN;
  CERASTES_CHECK(v[1].m[1][1] == GREEN);  // <- here
  return v[0].m[0][0] == RED ? 0 : 1;
}
