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
void f(int c)
    CERASTES_REQUIRES(0 <= c && c < 2)
{
  struct W v[2];
  int i = 0;
  gw(&v[i++]);
  gw((i = c, &v[i]));
  struct W *q = v;
  gw(q++);
  gw(q);
}
