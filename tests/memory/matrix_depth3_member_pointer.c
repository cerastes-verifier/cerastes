// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): a pointer to an element, p = &v[i], reads and writes the cells as p->m[j][l] (the two-index path over a pointer), and a callee under owns(*p) gets the element's whole permission and returns it with its cell
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) (through a pointer the predicate of whole values does not apply) and items 7 and 13, before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

void bump(struct W* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->m[1][1] == 4)
{
  p->m[1][1] = 4;
}

int elem(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 3)
{
  struct W v[2];
  struct W* p = &v[i];
  p->m[j][l] = 3;
  return p->m[j][l];
}

int callee(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 4)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  bump(&v[i]);
  return v[i].m[1][1];
}
