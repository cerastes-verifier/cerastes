// LW3 item 1(e), the program_start branch (p1 + a global of B between the matrix and S): A and B collide at member 0 (2 and 3 cells); S has its array at member 1 only; a global scalar matrix, then a structure global of S
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct B {
  int b[3];
  int n;
};

struct S {
  int n;
  int s[5];
};

static int gm[2][3];
static struct B gb;
static struct S gs;

int main(void)
{
  struct A la = {{1, 2}, 3};
  struct B lb = {{1, 2, 3}, 4};
  gm[1][2] = 7;
  gs.s[4] = 5;
  gb.b[2] = 1;
  CERASTES_CHECK(gm[1][2] == 7 && gs.s[4] == 5);
  return la.a[1] + lb.b[2] - 5 + gm[1][2] - 7 + gs.s[4] - 5;
}
