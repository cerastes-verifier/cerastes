// LW3 item 1(e): a by-value structure H whose pointer leaf points to a Q (a[2]) beside a range formal of P (a[3]); P, Q collide at member 1; a read across them
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

struct H {
  struct Q *q;
};

int take(struct H h, struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*h.q) && cerastes_owns_range(p, 2) && p[1].a[2] == h.q->a[1] && h.q->a[1] == 4)
    CERASTES_ENSURES(x, cerastes_owns(*h.q) && cerastes_owns_range(p, 2) && x == 4)
{
  return p[1].a[2];
}

int main(void)
{
  struct Q sq = {1, {2, 4}};
  struct P vp[2] = {{1, {2, 3, 4}}, {4, {5, 6, 4}}};
  struct H h = {&sq};
  int x = take(h, vp);
  return x - 4;
}
