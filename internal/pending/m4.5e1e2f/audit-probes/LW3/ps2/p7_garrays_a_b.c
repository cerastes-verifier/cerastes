// LW3 (p5 localized): global arrays of A and B (colliding at member 0), no S
#include <cerastes.h>

struct A {
  int a[2];
  int n;
};

struct B {
  int b[3];
  int n;
};

static struct A gaa[2];
static struct B gba[2];

int main(void)
{
  gaa[1].a[1] = 2;
  gba[1].b[2] = 3;
  CERASTES_CHECK(gaa[1].a[1] == 2 && gba[1].b[2] == 3);
  return gaa[1].a[1] - 2 + gba[1].b[2] - 3;
}
