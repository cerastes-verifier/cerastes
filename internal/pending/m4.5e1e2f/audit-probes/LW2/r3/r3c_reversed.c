// LW2 item 1 control: r3 with the comparison reversed (the loaded pointer first: the line belongs to the loaded pointer's group)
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
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*c) && cerastes_owns(*c->q) && c->q->b[2] == p[1].a[1] && c->q->b[2] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct B sb = {1, {2, 3, 4}};
  struct C sc = {&sb};
  int x = fra(va, &sc);
  return x - 4;
}
