#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
struct W {
  int n;
  int m[2][2];
};
struct A {
  int n;
  struct P e[2];
};
void gw(struct W *)
{
  (void)0;
}
int hw(struct W *)
{
  return 0;
}
void ga(struct A *)
{
  (void)0;
}
void gr(struct A *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 1)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)q;
  (void)m;
}
void f(void)
{
  struct A v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  gr(&v[1], 1);
  ga(&v[0]);
  ga(&v[1]);
}
