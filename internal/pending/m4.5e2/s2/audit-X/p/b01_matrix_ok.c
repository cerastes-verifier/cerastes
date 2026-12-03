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
void f(void)
{
  struct W v[2];
  gw(&v[0]);
  gw(&v[1]);
  gw(v);
  gw(&v[2]);
  gw(v + 1);
}
