#include <cerastes.h>
struct U { int n; int m[2][3]; int k; };
struct V { struct U u; int z; };
static struct V gv = {{7, {{1, 2, 3}, {4, 5, 6}}, 9}, 8};
int main(void)
{
  CERASTES_CHECK(gv.u.n == 7 && gv.u.m[1][2] == 6 && gv.u.m[0][0] == 1 && gv.u.k == 9 && gv.z == 8);
  return 0;
}
void g05_ok(void);
