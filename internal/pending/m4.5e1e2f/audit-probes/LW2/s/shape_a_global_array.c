// LW shape A: x4's unit (a zero-filled struct P global gp, struct Q local) plus a global ARRAY of P, gpa, read in main (an array cell and the q of an element); struct Q and struct P collide at member 1 (an array of 2 against an array of 3)
#include <stddef.h>
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

static struct P gp;
static struct P gpa[2];

int main(void)
{
  struct Q t = {1, {2, 5}};
  CERASTES_CHECK(gp.a[2] == 0 && t.a[1] == 5);
  CERASTES_CHECK(gpa[1].a[2] == 0);
  CERASTES_CHECK(gpa[1].q == NULL);
  return gp.a[2] + gpa[1].a[2] + (t.a[1] - 5);
}
