// LW3 item 1(d): r3d with `c` pointing at a `static struct C` (and its B a `static` too) that is never a local; A collides with B at member 1
#include <cerastes.h>

struct A {
  int n;
  int a[2];
};

struct B {
  int n;
  int b[3];
};

struct C {
  struct B *q;
};

int fra(struct A *p, struct C *c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && p[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && r == 4)
{
  return p[1].a[1];
}

static struct B sb = {1, {2, 3, 4}};
static struct C sc = {&sb};

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  int x = fra(va, &sc);
  return x - 4;
}
