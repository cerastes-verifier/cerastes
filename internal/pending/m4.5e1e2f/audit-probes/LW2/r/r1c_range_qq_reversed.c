// LW2 item 1 control: r1 with the comparison reversed (the loaded pointer first: the line is the loaded pointer's group, not p's)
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
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns(*qq) && cerastes_owns(**qq) && (*qq)->b[2] == p[1].a[1])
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
