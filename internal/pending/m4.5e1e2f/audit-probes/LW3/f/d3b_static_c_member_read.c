// LW3 item 1(d): d1 with a read across: p[1].a[1] == c->q->b[2] (r3's fact), C and B static only
// LW3 second version: the value of c->q->b[2] stated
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
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && p[1].a[1] == c->q->b[2] && c->q->b[2] == 4)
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
