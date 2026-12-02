#include <cerastes.h>
struct S { int a[5]; int n; };
static int gm[3][2] = {{1, 2}, {3, 4}, {5, 6}};
static struct S gs[2];
int main(void)
{
  struct S s = {{1, 2, 3, 4, 5}, 6};
  gs[0] = gs[1];
  gs[1] = s;
  gm[1][0] = gm[2][1] + s.a[4];
  CERASTES_CHECK(gm[1][0] == 11 && gs[1].a[4] == 5);
  return 0;
}
