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
int f(int c)
{
  struct W v[2];
  gw(c ? &v[0] : &v[1]);
  if (c && hw(&v[1])) {
    return 1;
  }
  int z = c ? hw(&v[0]) : hw(&v[1]);
  return z;
}
