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
struct HW {
  struct W *w;
};
void f(struct HW *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->w))
    CERASTES_ENSURES(cerastes_reads(*h) && cerastes_live(h->w))
{
  gw(h->w);
}
