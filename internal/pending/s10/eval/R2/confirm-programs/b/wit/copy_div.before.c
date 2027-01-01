#include <cerastes.h>
struct P { int a; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int main(void)
{
  int x = 0;
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{10}, {11}};
  int i = bump(&x);
  d[i] = s[x];
  return 5 / (11 - d[1].a) - 5;
}
