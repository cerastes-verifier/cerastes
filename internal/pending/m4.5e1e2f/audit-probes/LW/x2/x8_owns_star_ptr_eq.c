// LW extra class: owns(*p) on struct P with an ensures that compares p->q with its old value and states an array cell; struct Q collides at member 1
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

void set2(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->q == cerastes_old(p->q) && p->a[2] == 8)
{
  for (int i = 0; i < 3; i++)
      CERASTES_INVARIANT(0 <= i && i <= 3 && p->q == cerastes_old(p->q) && (i <= 2 || p->a[2] == 8))
      CERASTES_DECREASES(3 - i)
  {
    p->a[i] = 8;
  }
}

int use(void)
    CERASTES_ENSURES(r, r == 8)
{
  struct Q t = {1, {2, 5}};
  struct P s = {&t, {0, 0, 4}};
  set2(&s);
  return s.a[2];
}
