// LW3 item 1(e), the program_start branch: A and B collide at member 0; a global ARRAY of A, a global array of B, then a structure global of S (array at member 1 only)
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

static struct A gaa[2];
static struct B gba[2];
static struct S gs;

int main(void)
{
  gaa[1].a[1] = 2;
  gba[1].b[2] = 3;
  gs.s[4] = 5;
  CERASTES_CHECK(gaa[1].a[1] == 2 && gba[1].b[2] == 3 && gs.s[4] == 5);
  return gaa[1].a[1] - 2 + gba[1].b[2] - 3 + gs.s[4] - 5;
}
