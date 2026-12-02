// LW extra class: a global array of struct P (a pointer to struct Q and an int[3] at member 1) read under reads(gpa) in a contract that also loads gpa[0].q; struct Q has int[2] at member 1
#include <cerastes.h>
#include <stddef.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

static struct P gpa[2];

int peek(void)
    CERASTES_REQUIRES(cerastes_reads(gpa) && gpa[1].a[2] == 0 && gpa[0].q == NULL)
    CERASTES_ENSURES(r, cerastes_reads(gpa) && r == 0)
{
  return gpa[1].a[2];
}

int main(void)
{
  struct Q t = {1, {2, 5}};
  CERASTES_CHECK(t.a[1] == 5);
  return peek();
}
