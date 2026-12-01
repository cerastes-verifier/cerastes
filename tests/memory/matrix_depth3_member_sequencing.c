// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 11 (sequencing): two writes in one expression to cells that differ in a literal index are two objects, so the expression is not unsequenced
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 11, before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 3)
{
  struct W v[2];
  int x = (v[i].m[0][0] = 1) + (v[i].m[1][1] = 2);
  return x + 0 * v[i].m[0][0];
}
