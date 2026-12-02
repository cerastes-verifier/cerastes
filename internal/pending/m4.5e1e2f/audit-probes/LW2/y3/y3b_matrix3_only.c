// LW2 item 2 variant: y3 with only the matrix of rows of 3 (B's count): the 405 mutant restates A's rows at 3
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

  int m3[2][3] = {{1, 2, 3}, {4, 5, 6}};
  struct A sa = {{2, 4}, 1};
  struct B sb = {{2, 3, 5}, 1};
  int x = fa(&sa) + fb(&sb);
  return x - 9 + m3[1][2] - 6;
}
