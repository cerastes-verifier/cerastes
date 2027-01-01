#include <cerastes.h>
struct S { int x; int y; };
int differ(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p != q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == 1)
{
  return 1;
}
int main(void)
{
  struct S s = {1, 2};
  return differ(&s.x + 1, &s.y) - 1;
}
