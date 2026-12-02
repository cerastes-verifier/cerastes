// LW extra class: a zero-filled structure global of struct P (a null pointer to struct Q and an array of 3); struct Q has an array of 2 at the same member index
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

int main(void)
{
  struct Q t = {1, {2, 5}};
  CERASTES_CHECK(gp.a[2] == 0 && t.a[1] == 5);
  return gp.a[2];
}
