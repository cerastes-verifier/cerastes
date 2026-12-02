#include <cerastes.h>
struct Q { int n; int a[2]; };
struct R { int n; int a[5]; };
static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}};
static struct R gr[1] = {{1, {2, 3, 4, 5, 6}}};
int main(void)
{
  CERASTES_CHECK(gq[1].a[1] == 6 && gr[0].a[4] == 6);
  return 0;
}
