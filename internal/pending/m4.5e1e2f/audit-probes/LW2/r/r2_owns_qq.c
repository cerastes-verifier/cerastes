// LW2 item 1: r1 without the range (owns(*p)): a witnessed formal p (struct A *) whose contract line also uses a pointer loaded through qq (struct B **) as a block root; A and B collide at member 1
#include <cerastes.h>

struct A {
  int n;
  int a[2];
};

struct B {
  int n;
  int b[3];
};

int fa(struct A *p, struct B **qq)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*qq) && cerastes_owns(**qq) && p->a[1] == (*qq)->b[2])
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*qq) && cerastes_owns(**qq) && r == 4)
{
  return p->a[1];
}

int main(void)
{
  struct A sa = {1, {2, 4}};
  struct B sb = {1, {2, 3, 4}};
  struct B *pb = &sb;
  int x = fa(&sa, &pb);
  return x - 4;
}
