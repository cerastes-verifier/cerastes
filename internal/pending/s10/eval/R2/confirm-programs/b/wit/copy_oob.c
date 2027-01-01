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
  int t[2] = {0, 0};
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{1}, {2}};
  d[(int){bump(&x)}] = s[x];
  return t[d[1].a];
}
