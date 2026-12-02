// LW3 item 1(e), shape 1: a static global P whose member points to a static global Q (P, Q collide at member 1), passed to a function under owns(*p) and owns(*p->q)
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

static struct Q gq0 = {1, {2, 5}};
static struct P gp = {&gq0, {0, 7, 4}};

int f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*p->q) && p->a[1] == 7 && p->q->a[1] == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && p->q == cerastes_old(p->q) && cerastes_owns(*p->q) && r == 12)
{
  return p->a[1] + p->q->a[1];
}

int main(void)
{
  int r = f(&gp);
  CERASTES_CHECK(r == 12);
  return r - 12;
}
