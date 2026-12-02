// LW3 item 1(e): the root's type A states member 0 only; B and D collide at member 1; owns(*p) beside a loaded B, with a loop over c->q->b under the root's invariant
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

int sum(struct A *p, struct C *c)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*c) && cerastes_owns(*c->q) && p->a[1] == 1 && c->q->b[0] == 1 && c->q->b[1] == 1 && c->q->b[2] == 1)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*c) && c->q == cerastes_old(c->q) && cerastes_owns(*c->q) && r == 4)
{
  int s = p->a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 1 + i && p->a[1] == 1 && c->q->b[0] == 1 && c->q->b[1] == 1 && c->q->b[2] == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s = s + c->q->b[i];
    i++;
  }
  return s;
}

int main(void)
{
  struct A sa = {{0, 1}, 0};
  struct B sb = {1, {1, 1, 1}};
  struct C sc = {&sb};
  struct D sd = {1, {1, 2, 3, 4}};
  int x = sum(&sa, &sc);
  return x - 4 + sd.d[0] - 1;
}
