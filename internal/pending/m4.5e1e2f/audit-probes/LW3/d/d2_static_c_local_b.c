// LW3 item 1(d): r3d with `c` a zero-filled `static struct C` set in main to a LOCAL struct B; C is never a local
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

static struct C sc;

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct B sb = {1, {2, 3, 4}};
  sc.q = &sb;
  int x = fra(va, &sc);
  sc.q = 0;
  return x - 4;
}
