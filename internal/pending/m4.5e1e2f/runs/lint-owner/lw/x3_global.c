// LW extra class: a structure global of struct P whose pointer member points to a structure global of struct Q; P and Q collide at member 1
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

static struct Q gq0 = {1, {2, 5}};
static struct P gp = {&gq0, {0, 7, 4}};

int main(void)
{
  CERASTES_CHECK(gp.a[1] == 7);
  CERASTES_CHECK(gp.q->a[1] == 5);
  return gp.a[1] - 7;
}
