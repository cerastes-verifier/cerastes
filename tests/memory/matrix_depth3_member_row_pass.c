// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 5 and 7: a row of the member, v[i].m[j], decays to a pointer to its first cell and is passed to a callee under owns_range(q, 2): the callee's write is the row's cell
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and the row-to-pointer decay of items 5 and 7, before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

void set(int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(q, 2) && q[1] == 7)
{
  q[1] = 7;
}

int use(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 7)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  set(v[i].m[j]);
  return v[i].m[j][1];
}
