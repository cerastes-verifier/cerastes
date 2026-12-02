// LW2 item 2: y1's two types with the array member at member 0 (A: 2 cells, B: 3), fa and fb under owns, and local MATRICES of scalars whose row allocations
// (alloc_arr_row_int_2, alloc_arr_row_int_3) state len(member(<row>, 0)) == 2 and == 3: does a witnessed group survive both ablations through them?
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct B {
  int b[3];
  int n;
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

int main(void)
{
  int m2[2][2] = {{1, 2}, {3, 4}};
  int m3[2][3] = {{1, 2, 3}, {4, 5, 6}};
  struct A sa = {{2, 4}, 1};
  struct B sb = {{2, 3, 5}, 1};
  int x = fa(&sa) + fb(&sb);
  return x - 9 + m2[1][1] - 4 + m3[1][2] - 6;
}
