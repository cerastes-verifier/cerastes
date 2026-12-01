// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): the matrix member at every position of the element (first, between two cells, beside an array member of scalars): the member's own index is in every row, and a cell of the array member and a cell of the matrix are different objects
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 3 (the layout: the member's own index), before any run: verifies
#include <cerastes.h>

struct WF {
  int m[2][2];
  int n;
};

struct WM {
  int a;
  int m[2][2];
  int b;
};

struct WA {
  int a[3];
  int m[2][2];
};

int first(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 5)
{
  struct WF v[2];
  v[i].m[j][l] = 5;
  v[i].n = 1;
  return v[i].m[j][l];
}

int middle(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 8)
{
  struct WM v[2];
  v[i].a = 1;
  v[i].m[j][l] = 5;
  v[i].b = 2;
  return v[i].a + v[i].m[j][l] + v[i].b;
}

int beside_array(int i, int j, int k, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= k && k < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 3)
{
  struct WA v[2];
  v[i].a[j] = 1;
  v[i].m[k][l] = 2;
  return v[i].a[j] + v[i].m[k][l];
}
