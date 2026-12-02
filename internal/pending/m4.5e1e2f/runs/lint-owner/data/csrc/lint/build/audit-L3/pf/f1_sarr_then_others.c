#include <cerastes.h>
struct Q { int n; int a[2]; };
struct R { int n; int a[5]; };
static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}};
static int plain[4] = {1, 2, 3, 4};
static int x = 7;
static int y = 8;
int main(void)
{
  struct R r = {1, {1, 2, 3, 4, 5}};
  CERASTES_CHECK(gq[1].a[1] == 6 && plain[3] == 4 && x == 7 && y == 8 && r.a[4] == 5);
  return 0;
}
