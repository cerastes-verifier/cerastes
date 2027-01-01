#include <cerastes.h>
struct S { int v; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
struct O { struct S s; struct S t; };
int main(void)
{
  struct S s = {0};
  struct O o = {s, (struct S){bump(&s.v)}};
  CERASTES_CHECK(o.s.v == 0 && o.t.v == 1);
  return o.s.v;
}
