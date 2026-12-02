// LW3 item 1(e): the root's type A states member 0 only (no collision); B and D collide at member 1; a range over A beside an atom over a loaded B (through C) and a local D
// LW3 second version: the value of c->q->b[2] stated
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct B {
  int n;
  int b[3];
};

struct D {
  int n;
  int d[4];
};

struct C {
  struct B *q;
};

int fra(struct A *p, struct C *c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && p[1].a[1] == c->q->b[2] && c->q->b[2] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{
  struct A va[2] = {{{2, 3}, 1}, {{5, 4}, 4}};
  struct B sb = {1, {2, 3, 4}};
  struct C sc = {&sb};
  struct D sd = {1, {1, 2, 3, 4}};
  int x = fra(va, &sc);
  return x - 4 + sd.d[0] - 1;
}
