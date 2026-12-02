#include <cerastes.h>
struct U { int n; int m[2][3]; };
struct U gu = {7, {{1, 2, 3}, {4, 5, 6}}};
static struct U su = {8, {{1, 2, 3}, {4, 5, 6}}};

int rd(void)
    CERASTES_REQUIRES(cerastes_owns(gu))
    CERASTES_ENSURES(r, cerastes_owns(gu))
{
  return gu.m[1][0];
}

int main(void)
{
  gu.m[0][1] = 9;
  su.m[1][2] = su.m[1][2] + 1;
  CERASTES_CHECK(su.m[1][2] == 7 && su.m[0][0] == 1 && su.n == 8);
  return 0;
}
