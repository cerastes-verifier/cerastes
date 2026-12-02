// LW3 item 1(e): owns(*p) over a cell-and-array type P beside a range over Q reached by a loaded pointer from a local struct C; P, Q collide at member 1
// LW3 second version: the value stated
#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

struct C {
  struct Q *q;
};

int f(struct P *p, struct C *c, struct Q *r)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*c) && cerastes_owns_range(r, 2) && c->q == r && p->a[2] == r[1].a[1] && r[1].a[1] == 4)
    CERASTES_ENSURES(x, cerastes_owns(*p) && cerastes_owns(*c) && cerastes_owns_range(r, 2) && c->q == cerastes_old(c->q) && x == 4)
{
  return p->a[2];
}

int main(void)
{
  struct P sp = {0, {0, 0, 4}};
  struct Q vq[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct C sc = {vq};
  int x = f(&sp, &sc, vq);
  return x - 4;
}
