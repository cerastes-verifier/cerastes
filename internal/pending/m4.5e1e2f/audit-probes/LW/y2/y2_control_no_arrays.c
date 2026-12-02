// LW item 1 control: y1 without the local arrays of structures (no alloc_arr_struct_*), and fra not called (its range over A would allocate nothing)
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

int fra_unused(struct A *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[1].a[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{


  struct A sa = {1, {2, 4}};
  struct B sb = {1, {2, 3, 5}};
  int x = fa(&sa) + fb(&sb);
  return x - 9;
}
