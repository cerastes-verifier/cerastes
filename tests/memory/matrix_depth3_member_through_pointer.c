// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) (through a pointer the predicate of whole values does not apply: the place *p has no index step): t = *p reads the five cells of the element the pointer points to, and the cell-by-cell copy t.m[j][l] = v[i].m[j][l] is the ordinary three-index access
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 396 (the through-pointer read: measured 30 s on the end-to-end probe w7r; the cell-by-cell copy is the record's), before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int read_whole(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 6)
{
  struct W v[2];
  v[i].n = 0;
  v[i].m[0][0] = 0;
  v[i].m[0][1] = 6;
  v[i].m[1][0] = 0;
  v[i].m[1][1] = 0;
  struct W* p = &v[i];
  struct W t = *p;
  return t.m[0][1];
}

int cells_copied(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 7)
{
  struct W v[2];
  struct W t;
  v[i].m[j][l] = 7;
  t.m[j][l] = v[i].m[j][l];
  return t.m[j][l];
}
