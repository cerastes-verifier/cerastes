// LW2 item 1: a witnessed formal p (struct A *, a RANGE, whose rows a table's run reads) whose contract line also uses a pointer loaded through qq (struct B **) as a block root; A and B collide at member 1 (2 cells and 3)
#include <cerastes.h>

struct A {
  int n;
  int a[2];
};

struct B {
  int n;
  int b[3];
};

int fra(struct A *p, struct B **qq)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*qq) && cerastes_owns(**qq) && p[1].a[1] == (*qq)->b[2])
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && cerastes_owns(*qq) && cerastes_owns(**qq) && r == 4)
{
  return p[1].a[1];
}

int main(void)
{
  struct A va[2] = {{1, {2, 3}}, {4, {5, 4}}};
  struct B sb = {1, {2, 3, 4}};
  struct B *pb = &sb;
  int x = fra(va, &pb);
  return x - 4;
}
