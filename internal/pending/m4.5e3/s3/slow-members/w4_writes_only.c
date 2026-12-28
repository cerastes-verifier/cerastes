#include <cerastes.h>
#include <stddef.h>

struct W { int m0; int m1; int m2; int m3; };

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct W v[2];
  v[0].m0 = 1;
  v[0].m1 = 1;
  v[0].m2 = 1;
  v[0].m3 = 1;
  v[1].m0 = 1;
  v[1].m1 = 1;
  v[1].m2 = 1;
  v[1].m3 = 1;
  return 0;
}
