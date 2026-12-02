// LW3 item 1(e): two formals of colliding types A (a[2]) and B (b[3]) at member 1, ranges over both, a read across them
// LW3 second version: the value stated
#include <cerastes.h>

struct A {
  int n;
  int a[2];
};

struct B {
  int n;
  int b[3];
};

int g(struct A *p, struct B *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns_range(q, 2) && p[1].a[1] == q[1].b[2] && q[1].b[2] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns_range(q, 2) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct B vb[2] = {{1, {2, 3, 4}}, {1, {2, 3, 4}}};
  int x = g(va, vb);
  return x - 4;
}
