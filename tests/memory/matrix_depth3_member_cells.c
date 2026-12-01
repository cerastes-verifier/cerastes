// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 2 and 3 (the cell types of matrix_cells.c, now as a member of an element): a bool member whose zero fill is false, an enumeration member whose zero fill is its first enumerator, and a pointer member holding the address of x
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 2 and 3 (the zero fill gives the type's zero: false, the first enumerator), before any run: verifies
#include <cerastes.h>

enum color { RED, GREEN, BLUE };

struct WB { int n; bool m[2][3]; };
struct WE { enum color m[2][2]; int n; };
struct WQ { int n; int *m[2][2]; };

int bools(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(r, r == 1)
{
  struct WB v[2] = {};
  CERASTES_CHECK(!v[i].m[j][l] && v[i].n == 0);
  v[1].m[0][2] = true;
  CERASTES_CHECK(v[1].m[0][2] && !v[1].m[1][2] && !v[0].m[0][2] && !v[1].m[0][1] && v[1].n == 0);
  return v[1].m[0][2] + (v[i].m[j][l] ? 1 : 0) * 0;
}

int enums(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 1)
{
  struct WE v[2] = {};
  CERASTES_CHECK(v[i].m[j][l] == RED);
  v[1].m[0][1] = GREEN;
  return (v[1].m[0][1] == GREEN ? 1 : 0) + (v[i].m[j][l] == RED ? 0 : 0);
}

int ptrs(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 4)
{
  int x = 4;
  struct WQ v[2];
  v[i].m[j][l] = &x;
  return *v[i].m[j][l];
}
