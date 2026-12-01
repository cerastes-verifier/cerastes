// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 13 (Three dimensions: "T one of this item's cell types") and items 2 and 3 (the cell types of matrix_cells.c, one level deeper): the cell of a local cube may be bool (a flag cell whose value is its own range), an enumeration (the cell's value is in the enumeration's range) or a pointer to an object type (the cell's value is WF, the pointee keeps its own block): each cube is written and read at symbolic indexes, and the pointer cube holds the address of x and is dereferenced
// Pre-registered from record 0064 item 13 (Three dimensions) and items 2 and 3, before any run: verifies
#include <cerastes.h>

enum color { RED, GREEN, BLUE };

int bools(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 1)
{
  bool b[2][2][2] = {{{false, false}, {false, false}}, {{false, false}, {false, false}}};
  b[i][j][l] = true;
  return b[i][j][l] ? 1 : 0;
}

int enums(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 1)
{
  enum color e[2][2][2] = {{{RED, RED}, {RED, RED}}, {{RED, RED}, {RED, RED}}};
  e[i][j][l] = GREEN;
  return e[i][j][l] == GREEN ? 1 : 0;
}

int ptrs(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  int *p[2][2][2] = {{{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}};
  p[i][j][l] = &x;
  return *p[i][j][l];
}
