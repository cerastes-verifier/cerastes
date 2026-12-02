// LW item 1: two structure types with an array member at member index 1 (2 and 3 cells), each also allocated as a local ARRAY of structures (alloc_arr_struct_*),
// and a function on each pointer: does a witnessed group survive both ablations because alloc_arr_struct_* restates the member lengths?
#include <cerastes.h>

struct A {
  int n;
  int a[2];
};

struct B {
  int n;
  int b[3];
};

int fa(struct A *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 4)
{
  return p->a[1];
}

int fb(struct B *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && q->b[2] == 5)
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == 5)
{
  return q->b[2];
}

int fra(struct A *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct B vb[2] = {{1, {2, 3, 5}}, {4, {5, 6, 7}}};
  struct A sa = {1, {2, 4}};
  struct B sb = {1, {2, 3, 5}};
  int x = fa(&sa) + fb(&sb) + fra(va);
  return x - 13 + vb[0].b[2] - 5;
}
