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
struct HW {
  struct W *w;
  int k;
};
void f(void)
{
  struct HW h;
  h.k = 0;
  gw(h.w);
}
