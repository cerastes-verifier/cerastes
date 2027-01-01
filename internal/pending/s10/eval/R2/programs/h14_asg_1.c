// H14: an access in the right operand of || or && (a branch), then a conflicting access made after the branch closed
#include <cerastes.h>
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int two(int u, int v)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= v && v < 100)
    CERASTES_ENSURES(r, r == u * 10 + v)
{
  return u * 10 + v;
}
int main(void)
{
  int x = 0;
  int t[2] = {0, 0};
  int *p = &x;
  int *q = &x;
  int v = 0;
  t[(x != 0 || bump(p) > 0)] = *q; v = t[1];
  CERASTES_CHECK(v == 1);
  return (v == 1) ? 0 : 1;
}
