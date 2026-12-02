// LW3 (p5 localized): a structure global of A (a cell at member 1) beside a local of S (array at member 1 only); no collision, no array global
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct S {
  int n;
  int s[5];
};

static struct A ga;

int main(void)
{
  struct S ls = {1, {1, 2, 3, 4, 5}};
  ga.a[1] = 2;
  ga.n = 3;
  CERASTES_CHECK(ga.a[1] == 2 && ga.n == 3);
  return ga.a[1] - 2 + ls.s[4] - 5;
}
