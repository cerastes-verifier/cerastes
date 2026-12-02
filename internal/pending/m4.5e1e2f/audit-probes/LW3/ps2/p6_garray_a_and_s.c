// LW3 (p5 localized): a global array of A (array at member 0, a cell at member 1) beside a structure global of S (array at member 1 only); no collision
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct S {
  int n;
  int s[5];
};

static struct A gaa[2];
static struct S gs;

int main(void)
{
  gaa[1].a[1] = 2;
  gs.s[4] = 5;
  CERASTES_CHECK(gaa[1].a[1] == 2 && gs.s[4] == 5);
  return gaa[1].a[1] - 2 + gs.s[4] - 5;
}
