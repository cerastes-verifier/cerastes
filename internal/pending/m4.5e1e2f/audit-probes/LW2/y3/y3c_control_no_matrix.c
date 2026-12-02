// LW2 item 2 control: y3 without the matrices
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


  struct A sa = {{2, 4}, 1};
  struct B sb = {{2, 3, 5}, 1};
  int x = fa(&sa) + fb(&sb);
  return x - 9;
}
