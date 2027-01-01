#include <cerastes.h>
struct S { int v; };
struct P { int a; };
struct Q { struct P t[2]; };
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
  struct Q d = {{{0}, {0}}};
  struct Q s = {{{10}, {11}}};
  struct Q *pd = &d;
  pd->t[((struct S){bump(&x)}).v] = s.t[x];
  return 5 / (11 - d.t[1].a) - 5;
}
