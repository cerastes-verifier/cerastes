#include <cerastes.h>
#include <stddef.h>
struct W {
  int n;
  int m[2][2];
};
void gw(struct W *)
{
  (void)0;
}
void f(int c)
{
  struct W v[2];
  gw(&v[c ? 1 : 0]);
}
