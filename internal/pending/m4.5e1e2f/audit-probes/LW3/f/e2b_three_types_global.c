// LW3 item 1(e), shape 3: three structure types; a range over A beside a static global C whose member points to a static B; A and B collide at member 1; a read across them
// LW3 second version: the value of c->q->b[2] stated and kept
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
  int c[4];
};

int fra(struct A *p, struct C *c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && p[1].a[1] == c->q->b[2] && c->q->b[2] == 4 && c->c[3] == 9)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && c->q->b[2] == cerastes_old(c->q->b[2]) && r == 13)
{
  return p[1].a[1] + c->c[3];
}

static struct B gb = {1, {2, 3, 4}};
static struct C gc = {&gb, {0, 0, 0, 9}};

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  int x = fra(va, &gc);
  CERASTES_CHECK(gc.q->b[2] == 4);
  return x - 13;
}
